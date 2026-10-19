#include "core/static_checker/staticChecker.h"
#include <ostream>
#include <utility>
#include <string>
#include <array>
#include <unordered_set>

std::ostream& operator<<(std::ostream& os, const SemanticError& node) {
    os << node.message << " [Ln " << node.location.line << ", Col " << node.location.column << "]\n";
    return os;
}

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
    return ValueType::Unknown;
}

namespace {
    bool isA(ValueType a, ValueType b) {
        return a == b || a == ValueType::Unknown;
    }

    const char* typeName(ValueType t) {
        switch(t) {
            case ValueType::Number: return "number";
            case ValueType::String: return "string";
            case ValueType::Bool: return "boolean";
            case ValueType::Player: return "player";
            case ValueType::Tile: return "tile";
            case ValueType::Card: return "card";
            case ValueType::Deck: return "deck";
            case ValueType::Function: return "function";
            case ValueType::Void: return "void";
            case ValueType::Unknown: return "unknown";
            case ValueType::Array: return "array";
            case ValueType::Object: return "object";
        }
        return "";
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
    // must match the globals and builtins that Game defines (see Game.h)
    for (auto fn: {"advance", "random", "win", "endturn", "print"})
        symbols.declare(fn, ValueType::Function);
    symbols.declare("settings", ValueType::Object);
    symbols.declare("board", ValueType::Object);
    symbols.declare("current_player", ValueType::Player);
    symbols.declare("tiles", ValueType::Array);
    symbols.declare("players", ValueType::Array);
    symbols.declare("default_player", ValueType::Object);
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

void StaticChecker::visit(const UnaryExprASTNode& node) {
    if (!node.getChild()) {
        report("Unary expression needs a child", node);
        return;
    }
    ValueType child = typeOf(*node.getChild());
    if(node.getOperation() == UnaryExprASTNode::Operation::Not) {
        if(!isA(child, ValueType::Bool)) {
            report("not needs a boolean value", node);
        }
        result = ValueType::Bool;
        return;
    }
    if (!isA(child, ValueType::Number)) {
        report("neg operand needs a number", node);
    }
    result = ValueType::Number;
}

ValueType StaticChecker::checkAssign(const BinaryExprASTNode& node) {
    const ExprASTNode* left = node.getLeft();

    auto* var = dynamic_cast<const VariableExprASTNode*>(left);

    ValueType value = typeOf(*node.getRight());

    if (var) {
        if (ValueType* existing = symbols.lookup(var->getName())) {
            if (*existing != ValueType::Unknown && value != ValueType::Unknown && *existing != value) {
                report(std::string(var->getName()) + " is already declared as " + typeName(*existing), *var);
            }
            else if (value != ValueType::Unknown) {
                *existing = value;
            }
        } else {
            symbols.declare(var->getName(), value);
        }
        return value;
    }

    auto* field_index = dynamic_cast<const BinaryExprASTNode*>(left);
    if (!field_index || (field_index->getOperation() != BinaryExprASTNode::Operation::Field && field_index->getOperation() != BinaryExprASTNode::Operation::Index)) {
        report("Can only assign to a variable, field, or array index", node);
        
    }
    else{
        typeOf(*left);
    } 
    return value;
} 

ValueType StaticChecker::checkField(const BinaryExprASTNode& node) {
    ValueType owner = typeOf(*node.getLeft());
    auto* field = dynamic_cast<const VariableExprASTNode*>(node.getRight());
    if (!field) {
        report(std::string("Expected a field name after '.'"), node);
        return ValueType::Unknown;
    }

    if (owner == ValueType::Number || owner == ValueType::String || owner == ValueType::Bool) {
        report(std::string("A ") + typeName(owner) + std::string("can't have fields"), node);
    }
    return ValueType::Unknown;
}

void StaticChecker::visit(const BinaryExprASTNode& node) {
    if (!node.getLeft() || !node.getRight()) {
        report("Binary expression needs a left and right child", node);
        return;
    }
    using Op = BinaryExprASTNode::Operation;

    Op op = node.getOperation();
    
    if (op == Op::Assign) {
        result = checkAssign(node);
        return;
    }

    if (op == Op::Field) {
        result = checkField(node);
        return;
    }

    ValueType left = typeOf(*node.getLeft());
    ValueType right = typeOf(*node.getRight());
    
    if (left == ValueType::Unknown || right == ValueType::Unknown) {
        result = ValueType::Unknown;
        return;
    }

    switch(op) {
        case Op::Add: case Op::Sub: case Op::Mul: case Op::Div: case Op::Mod:
            if (!isA(left, ValueType::Number) || !isA(right, ValueType::Number)) {
                report(std::string("Can't do arithmetic operations with ") + typeName(left) + " and " + typeName(right), node);
            }
                result = ValueType::Number;
                return;
                
        case Op::GT: case Op::GTE: case Op::LT: case Op::LTE:
            if (!isA(left, ValueType::Number) || !isA(right, ValueType::Number)) {
                report(std::string("Can't compare ") + typeName(left) + " and " + typeName(right), node);
            }
            result = ValueType::Bool;
            return;
            
        case Op::EQ: case Op::DNE:
            if (!isA(left, right)) {
                report(std::string("Cannot compare ") + typeName(left) + " and " + typeName(right), node);
            }
            result = ValueType::Bool;
            return;

        case Op::And: case Op::Or:
            if (!isA(left, ValueType::Bool) || !isA(right, ValueType::Bool)) {
                report(std::string("Can't do boolean operations with ") + typeName(left) + " and " + typeName(right), node);
            }
            result = ValueType::Bool;
            return;

        case Op::Index:
            if (!isA(left, ValueType::Array) || !isA(right, ValueType::Number)) {
                report(std::string("Can't index ") + typeName(left) + " with " + typeName(right), node);
            }
            result = ValueType::Unknown;
            return;

        default:
            result = ValueType::Unknown;
            return;
    }

}

void StaticChecker::visit(const CallExprASTNode& node) {
    ValueType fn = typeOf(*node.getFn());
    if (!isA(fn, ValueType::Function)) {
        report(std::string("Can't call a ") + typeName(fn), node);
    }
    for (const auto& arg : node.getParams()) typeOf(*arg);
    result = ValueType::Unknown;
}

void StaticChecker::visit(const FunctionExprASTNode& node) {
    int savedLoopDepth = loopDepth;
    loopDepth = 0;
    functionDepth++;
    symbols.pushScope();

    for (const auto& param : node.getParams()) {
        auto* p = dynamic_cast<const VariableExprASTNode*>(param.get());
        if (!symbols.declare(p->getName(), ValueType::Unknown)) {
            report(std::string("Duplicate parameter name ") + std::string(p->getName()), *p);
        }
    }

    visit(*node.getBody());

    symbols.popScope();
    loopDepth = savedLoopDepth;
    result = ValueType::Function;
}

void StaticChecker::visit(const OptionASTNode& node) {
    ValueType target = typeOf(*node.getTarget());
    if (!isA(target, ValueType::Player)) {
        report(std::string("Option target must be a player"), *node.getTarget());
    }

    typeOf(*node.getPrompt());

    if (node.getOptions().size() != node.getBodies().size()) {
        report("Every option needs a block of actions", node);
    }

    std::unordered_set<std::string_view> seen;
    for (const auto& option : node.getOptions()) {
        if (option->getLiteralType() != LiteralExprASTNode::Type::String) {
            report("Option labels must be a string", *option);
        }
        else if (!seen.insert(option->getValue()).second) {
            report("Option label must be unique", *option);
        }
    }

    for (const auto& body : node.getBodies()) {
        visit(*body);
    }
    result = ValueType::Void;

}

void StaticChecker::visit(const LoopASTNode& node) {
    ValueType cond = typeOf(*node.getCondition());
    if (!isA(cond, ValueType::Bool)) {
        report(std::string("Loop condition must be a boolean"), *node.getCondition());
    }
    loopDepth++;
    visit(*node.getBody());
    loopDepth--;
    result = ValueType::Void;

}

void StaticChecker::visit(const ForEachASTNode& node) {
    ValueType iterable = typeOf(*node.getIterable());
    if (!isA(iterable, ValueType::Array)) {
        report(std::string("foreach can only loop over an array, not a ") + typeName(iterable), *node.getIterable());
    }

    symbols.pushScope();
    symbols.declare(node.getVariable()->getName(), ValueType::Unknown);
    loopDepth++;
    visit(*node.getBody());
    loopDepth--;
    symbols.popScope();
    result = ValueType::Void;
}

void StaticChecker::visit(const ConditionalASTNode& node) {
    ValueType cond = typeOf(*node.getCondition());
    if (!isA(cond, ValueType::Bool)) {
        report(std::string("If condition must be true or false"), *node.getCondition());
    }
    visit(*node.getBody());
    visit(*node.getAlternative());

    result = ValueType::Void;
}

void StaticChecker::visit(const ReturnASTNode& node) {
    if (functionDepth == 0) {
        report("'return' can only  be used inside a function", node);
    }
    if (node.getValue()) typeOf(*node.getValue());
    result = ValueType::Void;
}

void StaticChecker::visit(const BreakASTNode& node) {
    if (loopDepth == 0) {
        report("'break' can only be used inside a loop", node);
    }
    result = ValueType::Void;
}
