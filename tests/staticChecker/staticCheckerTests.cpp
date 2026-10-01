#include "static_checker/staticChecker.h"
#include "Tester.hpp"
#include <iostream>
#include <string>
#include <utility>
#include <vector>

const std::string TEST_CATEGORY = "Static Checker";

using Nodes = std::vector<std::unique_ptr<ASTNode>>;
using Lit = LiteralExprASTNode::Type;


namespace {
    // helpers to build ASTs
    std::unique_ptr<ExprASTNode> var(std::string name) {
        return std::make_unique<VariableExprASTNode>(name);
    }

    std::unique_ptr<ExprASTNode> num(std::string value) {
        return std::make_unique<LiteralExprASTNode>(Lit::Number, value);
    }

    std::unique_ptr<ExprASTNode> str(std::string value) {
        return std::make_unique<LiteralExprASTNode>(Lit::String, value);
    }

    std::unique_ptr<ExprASTNode> boolean(std::string value) {
        return std::make_unique<LiteralExprASTNode>(Lit::Boolean, value);
    }

    std::unique_ptr<CodeBlockASTNode> block(Nodes body) {
        return std::make_unique<CodeBlockASTNode>(body);
    }

    template <typename... Ts>
    Nodes list(Ts... items) {
        Nodes v;
        (v.push_back(std::move(items)), ...);
        return v;
    }

    void expect(bool condition, const std::string& name) {
        Tester::instance().expect_equal(TEST_CATEGORY, condition, true, name);
    }

    void expectErrors(const std::string& name, Nodes body, size_t expected) {
        ProgramASTNode program(body);
        StaticChecker checker;
        checker.check(program);
        Tester::instance().expect_equal(TEST_CATEGORY, checker.getErrors().size(), expected, name);
    }
}

// SymbolTable tests
void testSymbolTable() {
    SymbolTable t;
    t.pushScope();
    expect(t.declare("x", ValueType::Number), "declare a new name returns true");
    expect(!t.declare("x", ValueType::String), "declare the same name twice in one scope returns false");
    expect(t.lookup("x") && *t.lookup("x") == ValueType::Number, "lookup finds the declared type");
    expect(t.lookup("y") == nullptr, "lookup of an unknown name returns nullptr");

    t.pushScope();
    expect(t.lookup("x") && *t.lookup("x") == ValueType::Number, "lookup sees outer scopes variables");
    expect(t.declare("x", ValueType::Bool), "inner scope may shadow an outer name");
    expect(*t.lookup("x") == ValueType::Bool, "lookup returns the innermost (shadowing) type");
    t.popScope();
    expect(*t.lookup("x") == ValueType::Number, "after popScope the outer type is back");

    *t.lookup("x") = ValueType::String;
    expect(*t.lookup("x") == ValueType::String, "lookup pointer can update the stored type");
}

void testChecker() {
    expectErrors("empty program", list(), 0);
    expectErrors("number literal", list(num("1")), 0);
    expectErrors("string literal", list(str("\"a\"")), 0);
    expectErrors("boolean literal", list(boolean("True")), 0);
    expectErrors("undeclered variable", list(var("x")), 1);
    expectErrors("two undeclered variables", list(var("x"), var("y")), 2);
    expectErrors("built-in variable player", list(var("player")), 0);
    expectErrors("built-in function move", list(var("move")), 0);
    expectErrors("built-in seen from a nested block", list(block(list(var("current_player")))), 0);
    expectErrors("undeclared variable in a nested block", list(block(list(var("x")))), 1);
}

void run_static_checker_tests() {
    testSymbolTable();;
    testChecker();
}