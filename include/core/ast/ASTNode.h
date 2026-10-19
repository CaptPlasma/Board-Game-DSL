#ifndef ASTNODE_H
#define ASTNODE_H

#include <vector>
#include <string>
#include <memory>

class ASTVisitor; // from astvisitor
struct Location; // from tokenizer

class ASTNode {
public:
    struct SourceLocation {
        size_t line = 0;
        size_t column = 0;

        SourceLocation() {}
        SourceLocation(Location); // efined in Parser.cpp
    };

    explicit ASTNode(SourceLocation loc = {}) : location(loc) {}
    virtual ~ASTNode() = default;

    friend std::ostream& operator<<(std::ostream& os, const ASTNode& node);
    friend bool operator==(const ASTNode& lhs, const ASTNode& rhs);

    virtual void accept(ASTVisitor& visitor) const = 0;

    const SourceLocation getLocation() const {return location;}

private:
    SourceLocation location;
};

class ExprASTNode : public ASTNode {
public:
    ExprASTNode(SourceLocation loc = {})
        : ASTNode(loc), parenClauseRoot(false) {}

    const bool isParenClauseRoot() const {return parenClauseRoot;}
    void setAsParenClauseRoot() {parenClauseRoot = true;}

private:
    bool parenClauseRoot;
};

class LiteralExprASTNode : public ExprASTNode {
public:
    enum class Type {Number, Boolean, String, None};

    LiteralExprASTNode(Type t, std::string_view val, SourceLocation loc = {})
        : ExprASTNode(loc), literalType(t), value(std::move(val)) {}

    const Type getLiteralType() const {return literalType;}
    const std::string_view getValue() const {return value;}

    void accept(ASTVisitor& visitor) const override;

private:
    Type literalType;
    std::string_view value;
};

class UnaryExprASTNode;
class CallExprASTNode;
class BinaryExprASTNode : public ExprASTNode {
public:
    enum class Operation {Add, Sub, Mul, Div, Mod, Assign, EQ, DNE, GT, LT, GTE, LTE, And, Or, Index, Field};

    BinaryExprASTNode(Operation operation, std::unique_ptr<ExprASTNode> left, std::unique_ptr<ExprASTNode> right, SourceLocation loc = {})
        : ExprASTNode(loc), operation(operation), left(std::move(left)), right(std::move(right)) {}

    const Operation getOperation() const {return operation;}
    const ExprASTNode* getLeft() const {return left.get();}
    const ExprASTNode* getRight() const {return right.get();}

    /***
     * precond: newRight has no left node
     */
    void rotateRight(std::unique_ptr<BinaryExprASTNode> newRight);
    void rotateRight(std::unique_ptr<UnaryExprASTNode> newRight);
    void rotateRight(std::unique_ptr<CallExprASTNode> newRight);
    /***
     * precond: right is nullptr
     */
    void setRight(std::unique_ptr<ExprASTNode> right);
    void setLeft(std::unique_ptr<ExprASTNode> left);

    void accept(ASTVisitor& visitor) const override;

private:
    Operation operation;
    std::unique_ptr<ExprASTNode> left;
    std::unique_ptr<ExprASTNode> right;
};

class UnaryExprASTNode : public ExprASTNode {
public:
    enum class Operation {Not, Neg, Pos};

    UnaryExprASTNode(Operation operation, std::unique_ptr<ExprASTNode> child, SourceLocation loc = {})
        : ExprASTNode(loc), operation(operation), child(std::move(child)) {}

    const Operation getOperation() const {return operation;}
    const ExprASTNode* getChild() const {return child.get();}
    
    void setChild(std::unique_ptr<ExprASTNode>);
    void rotateChild(std::unique_ptr<BinaryExprASTNode> newChild);
    void rotateChild(std::unique_ptr<CallExprASTNode> newChild);

    void accept(ASTVisitor& visitor) const override;

private:
    Operation operation;
    std::unique_ptr<ExprASTNode> child;
};

class VariableExprASTNode : public ExprASTNode {
public:
    VariableExprASTNode(std::string_view name, SourceLocation loc = {})
        : ExprASTNode(loc), name(name) {}
    
    const std::string_view getName() const {return name;}

    void accept(ASTVisitor& visitor) const override;

private:
    std::string_view name;
};

class ArrayExprASTNode : public ExprASTNode {
public:
    ArrayExprASTNode(std::vector<std::unique_ptr<ExprASTNode>> members, SourceLocation loc = {})
        : ExprASTNode(loc), members(std::move(members)) {}

    const std::vector<std::unique_ptr<ExprASTNode>>& getMembers() const {return members;}

    void accept(ASTVisitor& visitor) const override;

private:
    std::vector<std::unique_ptr<ExprASTNode>> members;
};

class CodeBlockASTNode : public ASTNode {
public:
    CodeBlockASTNode(std::vector<std::unique_ptr<ASTNode>> body, SourceLocation loc = {})
        : ASTNode(loc), body(std::move(body)) {}
    
    const std::vector<std::unique_ptr<ASTNode>>& getBody() const {return body;}

    void accept(ASTVisitor& visitor) const override;

private:
    std::vector<std::unique_ptr<ASTNode>> body;
};

class ProgramASTNode : public ASTNode {
public:
    ProgramASTNode(std::vector<std::unique_ptr<ASTNode>> body, SourceLocation loc = {})
        : ASTNode(loc), body(std::move(body)) {}
    
    const std::vector<std::unique_ptr<ASTNode>>& getBody() const {return body;}

    void accept(ASTVisitor& visitor) const override;

private:
    std::vector<std::unique_ptr<ASTNode>> body;
};

class FunctionExprASTNode : public ExprASTNode {
public:
    FunctionExprASTNode(std::vector<std::unique_ptr<ExprASTNode>> params, std::unique_ptr<CodeBlockASTNode> body, SourceLocation loc = {})
        : ExprASTNode(loc), params(std::move(params)), body(std::move(body)) {}
    
    const std::vector<std::unique_ptr<ExprASTNode>>& getParams() const {return params;}
    const CodeBlockASTNode* getBody() const {return body.get();}

    void accept(ASTVisitor& visitor) const override;

private:
    std::vector<std::unique_ptr<ExprASTNode>> params;
    std::unique_ptr<CodeBlockASTNode> body;
};

class CallExprASTNode : public ExprASTNode {
public:
    CallExprASTNode(std::unique_ptr<ExprASTNode> fn, std::vector<std::unique_ptr<ExprASTNode>> params, SourceLocation loc = {})
        : ExprASTNode(loc), fn(std::move(fn)), params(std::move(params)) {}
    
    const ExprASTNode* getFn() const {return fn.get();}
    const std::vector<std::unique_ptr<ExprASTNode>>& getParams() const {return params;}

    void setFn(std::unique_ptr<ExprASTNode> fn);

    void accept(ASTVisitor& visitor) const override;

private:
    std::unique_ptr<ExprASTNode> fn;
    std::vector<std::unique_ptr<ExprASTNode>> params;
};

class OptionASTNode : public ASTNode {
public:
    OptionASTNode(std::unique_ptr<ExprASTNode> target, std::unique_ptr<LiteralExprASTNode> prompt, std::vector<std::unique_ptr<LiteralExprASTNode>> options, std::vector<std::unique_ptr<CodeBlockASTNode>> bodies, SourceLocation loc = {})
        : ASTNode(loc), target(std::move(target)), prompt(std::move(prompt)), options(std::move(options)), bodies(std::move(bodies)) {}
    
    const ExprASTNode* getTarget() const {return target.get();}
    const LiteralExprASTNode* getPrompt() const {return prompt.get();}
    const std::vector<std::unique_ptr<LiteralExprASTNode>>& getOptions() const {return options;};
    const std::vector<std::unique_ptr<CodeBlockASTNode>>& getBodies() const {return bodies;};

    void accept(ASTVisitor& visitor) const override;

private:
    std::unique_ptr<ExprASTNode> target;
    std::unique_ptr<LiteralExprASTNode> prompt;
    std::vector<std::unique_ptr<LiteralExprASTNode>> options;
    std::vector<std::unique_ptr<CodeBlockASTNode>> bodies;
};

class LoopASTNode : public ASTNode {
public:
    LoopASTNode(std::unique_ptr<ExprASTNode> condition, std::unique_ptr<CodeBlockASTNode> body, SourceLocation loc = {})
        : ASTNode(loc), condition(std::move(condition)), body(std::move(body)) {}

    const ExprASTNode* getCondition() const {return condition.get();}
    const CodeBlockASTNode* getBody() const {return body.get();}

    void setCondition(std::unique_ptr<ExprASTNode> condition) {this->condition = std::move(condition);};
    void setBody(std::unique_ptr<CodeBlockASTNode> body) {this->body = std::move(body);};

    void accept(ASTVisitor& visitor) const override;

private:
    std::unique_ptr<ExprASTNode> condition;
    std::unique_ptr<CodeBlockASTNode> body;
};

class ForEachASTNode : public ASTNode {
public:
    ForEachASTNode(
        std::unique_ptr<VariableExprASTNode> variable, std::unique_ptr<ExprASTNode> iterable, 
        std::unique_ptr<CodeBlockASTNode> body, SourceLocation loc = {}
    )
        : ASTNode(loc), variable(std::move(variable)), iterable(std::move(iterable)), body(std::move(body)) {}

    const VariableExprASTNode* getVariable() const {return variable.get();}
    const ExprASTNode* getIterable() const {return iterable.get();}
    const CodeBlockASTNode* getBody() const {return body.get();}

    void setVariable(std::unique_ptr<VariableExprASTNode> variable) {this->variable = std::move(variable);};
    void setIterable(std::unique_ptr<ExprASTNode> iterable) {this->iterable = std::move(iterable);};
    void setBody(std::unique_ptr<CodeBlockASTNode> body) {this->body = std::move(body);};

    void accept(ASTVisitor& visitor) const override;

private:
    std::unique_ptr<VariableExprASTNode> variable;
    std::unique_ptr<ExprASTNode> iterable;
    std::unique_ptr<CodeBlockASTNode> body;
};

class ConditionalASTNode : public ASTNode {
public:
    ConditionalASTNode(std::unique_ptr<ExprASTNode> condition, std::unique_ptr<CodeBlockASTNode> body, std::unique_ptr<CodeBlockASTNode> alternative, SourceLocation loc = {})
        : ASTNode(loc), condition(std::move(condition)), body(std::move(body)), alternative(std::move(alternative)) {}
    
    const ExprASTNode* getCondition() const {return condition.get();}
    const CodeBlockASTNode* getBody() const {return body.get();}
    const CodeBlockASTNode* getAlternative() const {return alternative.get();}

    void setCondition(std::unique_ptr<ExprASTNode> condition) {this->condition = std::move(condition);};
    void setBody(std::unique_ptr<CodeBlockASTNode> body) {this->body = std::move(body);};
    void setAlternative(std::unique_ptr<CodeBlockASTNode> alternative) {this->alternative = std::move(alternative);};

    void accept(ASTVisitor& visitor) const override;

private:
    std::unique_ptr<ExprASTNode> condition;
    std::unique_ptr<CodeBlockASTNode> body;
    std::unique_ptr<CodeBlockASTNode> alternative;
};

class ReturnASTNode : public ASTNode {
public:
    ReturnASTNode(std::unique_ptr<ExprASTNode> value, SourceLocation loc = {})
        : ASTNode(loc), value(std::move(value)) {}

    const ExprASTNode* getValue() const {return value.get();}

    void accept(ASTVisitor& visitor) const override;

private:
    std::unique_ptr<ExprASTNode> value;
};

class BreakASTNode : public ASTNode {
public:
    BreakASTNode(SourceLocation loc = {})
        : ASTNode(loc) {}

    void accept(ASTVisitor& visitor) const override;
};

class ErrorASTNode : public ASTNode {
public:
    ErrorASTNode(std::string message = "error", SourceLocation loc = {})
        : ASTNode(loc), message(message) {}

    const std::string getMessage() const {return message;}

    void accept(ASTVisitor& visitor) const override;

private:
    std::string message;
};

class ExprErrorASTNode : public ErrorASTNode, public ExprASTNode {
public:
    ExprErrorASTNode(std::string message = "error", SourceLocation loc = {})
        : ErrorASTNode(message, loc), ExprASTNode(loc) {}
        
    void accept(ASTVisitor& visitor) const override {ErrorASTNode::accept(visitor);}
};

class FuncErrorASTNode : public ErrorASTNode, public FunctionExprASTNode {
public:
    FuncErrorASTNode(std::string message = "error", SourceLocation loc = {})
        : ErrorASTNode(message, loc), FunctionExprASTNode({}, nullptr, loc) {}
    
    void accept(ASTVisitor& visitor) const override {ErrorASTNode::accept(visitor);}
};

#endif