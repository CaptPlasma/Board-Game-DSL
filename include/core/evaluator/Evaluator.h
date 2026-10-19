#ifndef EVALUATOR_H
#define EVALUATOR_H

#include <map>
#include <stdexcept>
#include <string>
#include <vector>

#include "core/ast/ASTVisitor.h"
#include "core/evaluator/Console.h"
#include "core/evaluator/Value.h"

// Stops the program with an error message. If a source location is given
// (line 0 means "none"), the message starts with "line L, column C: ".
// It throws a std::runtime_error, which main() catches to print and exit.
[[noreturn]] void fail(const std::string& message, SourceLocation where = SourceLocation());

// break, return, endturn() and win() jump out of whatever code is running.
//   BreakSignal    caught by the nearest loop
//   ReturnSignal   caught by the function call
//   EndTurnSignal  caught by the game's turn loop
//   WinSignal      caught by the game's turn loop
struct BreakSignal   {};
struct ReturnSignal  { Value value; };
struct EndTurnSignal {};
struct WinSignal     {};

// Runs the program by walking its AST.
// Knows: Variables, expressions, if/while, functions.
// Does not Know: boards, players (Game class adds them as global variables and builtin functions)
// Errors in the program stop the run with fail().
// The AST (and the source text it points into) must outlive the Evaluator.
class Evaluator : private ASTVisitor {
public:
    explicit Evaluator(Console& console);

    // Runs top-level code, such as a whole ProgramASTNode.
    void execute(const ASTNode& node);

    // Calls a DSL function or a builtin with the given arguments.
    Value call(const Value& function, const std::vector<Value>& args, SourceLocation location = {});

    void defineGlobal(const std::string& name, const Value& value);
    bool hasGlobal(const std::string& name) const;
    Value getGlobal(const std::string& name) const;  // precond: hasGlobal(name)

private:
    // ASTVisitor: one visit per node type. Expressions leave their value in result.
    void visit(const LiteralExprASTNode& node) override;
    void visit(const BinaryExprASTNode& node) override;
    void visit(const UnaryExprASTNode& node) override;
    void visit(const VariableExprASTNode& node) override;
    void visit(const ArrayExprASTNode& node) override;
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

    // Evaluates an expression and returns its value.
    Value eval(const ASTNode* node);

    // Runs each statement in order. Does nothing for nullptr.
    void runBlock(const CodeBlockASTNode* block);

    // Pieces of visit(BinaryExprASTNode)
    void evalAssign(const BinaryExprASTNode& node);
    void assignField(const BinaryExprASTNode& access, const Value& value);
    void assignIndex(const BinaryExprASTNode& access, const Value& value);
    Value evalLogical(const BinaryExprASTNode& node);
    Value evalField(const BinaryExprASTNode& node);
    Value evalIndex(const BinaryExprASTNode& node);
    Value applyOperator(BinaryExprASTNode::Operation operation, const Value& left,
                        const Value& right, SourceLocation location);

    // Type checks that stop with a readable error message.
    double toNumber(const Value& value, SourceLocation location);
    bool toBool(const Value& value, SourceLocation location);
    ObjectPtr toObject(const Value& value, SourceLocation location);
    std::string fieldName(const BinaryExprASTNode& access);
    size_t checkedIndex(const Object& list, const Value& index, SourceLocation location);

    // Variables. Globals are visible everywhere. Each active function call also has its own
    // locals (a frame); only the innermost frame is visible, plus the globals.
    // if/while bodies do not create new scopes.
    const Value* findVariable(const std::string& name) const;  // nullptr if not found
    void setVariable(const std::string& name, const Value& value);

    Console& console;
    std::map<std::string, Value> globals;
    std::vector<std::map<std::string, Value>> frames;  // one per active function call
    Value result;  // the value of the expression most recently visited
};

#endif
