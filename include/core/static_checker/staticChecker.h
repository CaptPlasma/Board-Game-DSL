#ifndef STATIC_CHECKER_H
#define STATIC_CHECKER_H

#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>
#include "core/ast/ASTNode.h"
#include "core/ast/ASTVisitor.h"

// initial static checker headers, subject to change depending on other components

enum class ValueType {
    Number,
    String,
    Bool,
    Player,
    Tile,
    Card,
    Deck,
    Function,
    Void,
    Unknown,
    Array,
    Object
};

struct SemanticError {
    std::string message;
    ASTNode::SourceLocation location;
};

std::ostream& operator<<(std::ostream& os, const SemanticError& node);

class SymbolTable {
    public:
        void pushScope();
        void popScope();
        bool declare(std::string_view name, ValueType type); // returns false if duplicate declaration
        ValueType* lookup(std::string_view name); // returns nullptr if not found

    private:
        std::vector<std::unordered_map<std::string, ValueType>> scopes; //stack of maps, back of the vector is the current scope
};

// semantic error handling
class StaticChecker : public ASTVisitor {
    public:
        bool check(const ProgramASTNode& program);
        const std::vector<SemanticError>& getErrors() const {return errors;}

        void visit(const LiteralExprASTNode& node) override;
        void visit(const BinaryExprASTNode& node) override;
        void visit(const UnaryExprASTNode& node) override;
        void visit(const VariableExprASTNode& node) override;
        void visit(const CodeBlockASTNode& node) override;
        void visit(const ProgramASTNode& node) override;
        void visit(const FunctionExprASTNode& node) override;
        void visit(const CallExprASTNode& node) override;
        void visit(const OptionASTNode& node) override;
        void visit(const LoopASTNode& node) override;
        void visit(const ForEachASTNode& node) override;
        void visit(const ConditionalASTNode& node) override;
        void visit(const ReturnASTNode& node) override;
        void visit(const BreakASTNode& node) override;

    private:
        ValueType typeOf(const ASTNode& node); // visits node and returns the type it produced

        ValueType checkAssign(const BinaryExprASTNode& node);
        ValueType checkField(const BinaryExprASTNode& node);
        void declareBuiltins();

        static ValueType getValueTypeFromLiteral(LiteralExprASTNode::Type type);
        void report(std::string message, const ASTNode& node); //records an error, with message, and node and adds that to errors

        SymbolTable symbols;
        std::vector<SemanticError> errors;
        ValueType result = ValueType::Unknown; // type produced by the most recent visit

        // variables to track AST depth
        int loopDepth = 0;
        int functionDepth = 0;
};

#endif // STATIC_CHECKER_H
