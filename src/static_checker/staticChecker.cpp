#include "static_checker/staticChecker.h"
#include <utility>

void SymbolTable::pushScope() {
    scopes.emplace_back();
}

void SymbolTable::popScope() {
    scopes.pop_back();
}

// returns true if the symbol was declared, false if it was already declared
bool SymbolTable::declare(std::string_view name, ValueType type) {
    auto [it, inserted] = scopes.back().emplace(std::string(name), type);
    return inserted;
}

// returns nullptr if the symbol was not found
ValueType* SymbolTable::lookup(std::string_view name) {
    for (auto scope = scopes.rbegin(); scope != scopes.rend(); ++scope) {
        auto found = scope->find(std::string(name));
        if (found != scope->end()) {
            return &found->second;
        }
    }
    return nullptr;
}


void StaticChecker::report(std::string message, const ASTNode& node) {
    errors.push_back({std::move(message), node.getLocation()});
}

ValueType StaticChecker::getValueTypeFromLiteral(LiteralExprASTNode::Type type) {
    switch(type){
        case LiteralExprASTNode::Type::Number: return ValueType::Number;
        case LiteralExprASTNode::Type::Boolean: return ValueType::Bool;
        case LiteralExprASTNode::Type::String: return ValueType::String;
    }
}


ValueType StaticChecker::typeOf(const ASTNode& node) {
    result = ValueType::Unknown;
    node.accept(*this);
    return result;
}

bool StaticChecker::check(const ProgramASTNode& programNode) {
    errors.clear();
    symbols = SymbolTable{};
    loopDepth = 0;
    functionDepth = 0;
    visit(programNode);
    return errors.empty();
}

void StaticChecker::declareBuiltins() {
    for (auto fn: {"move", "advance", "roll"})
        symbols.declare(fn, ValueType::Function);
    symbols.declare("current_player", ValueType::Player);
    symbols.declare("player", ValueType::Player);
    //TODO: fill in the rest of the built in functions
}

void StaticChecker::visit(const ProgramASTNode& node) {
    symbols.pushScope();
    declareBuiltins();
    for (auto& statement : node.getBody()) typeOf(*statement);
    symbols.popScope();
    result = ValueType::Void;
}

void StaticChecker::visit(const CodeBlockASTNode& node) {
    symbols.pushScope();
    for (auto& statement : node.getBody()) typeOf(*statement);
    symbols.popScope(); 
    result = ValueType::Void;
}

void StaticChecker::visit(const LiteralExprASTNode& node) {
    result = getValueTypeFromLiteral(node.getLiteralType());
}

void StaticChecker::visit(const VariableExprASTNode& node) {
    if (ValueType* t = symbols.lookup(node.getName())) {
        result = *t;
        return;
    }
    report(std::string(node.getName()) + " is not declared", node);
    result = ValueType::Unknown;
}

void StaticChecker::visit(const UnaryExprASTNode& node) {}

void StaticChecker::visit(const BinaryExprASTNode& node) {}

void StaticChecker::visit(const CallExprASTNode& node) {}

void StaticChecker::visit(const FunctionExprASTNode& node) {}

void StaticChecker::visit(const OptionASTNode& node) {}

void StaticChecker::visit(const LoopASTNode& node) {}

void StaticChecker::visit(const ConditionalASTNode& node) {}

void StaticChecker::visit(const ReturnASTNode& node) {}

void StaticChecker::visit(const BreakASTNode& node) {}
