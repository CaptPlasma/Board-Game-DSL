#include "core/static_checker/staticChecker.h"
#include "Tester.hpp"
#include <iostream>
#include <string>
#include <utility>
#include <vector>

const std::string TEST_CATEGORY = "Static Checker";

using Nodes = std::vector<std::unique_ptr<ASTNode>>;
using Lit = LiteralExprASTNode::Type;
using BinOp = BinaryExprASTNode::Operation;
using UnOp = UnaryExprASTNode::Operation;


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

    std::unique_ptr<ExprASTNode> bin(BinOp op, std::unique_ptr<ExprASTNode> left, std::unique_ptr<ExprASTNode> right) {
        return std::make_unique<BinaryExprASTNode>(op, std::move(left), std::move(right));
    }

    std::unique_ptr<ExprASTNode> un(UnaryExprASTNode::Operation op, std::unique_ptr<ExprASTNode> child) {
        return std::make_unique<UnaryExprASTNode>(op, std::move(child));
    }

    std::unique_ptr<ExprASTNode> field(std::unique_ptr<ExprASTNode> owner, std::string name) {
        return bin(BinOp::Field, std::move(owner), var(name));
    }

    std::unique_ptr<ExprASTNode> index(std::unique_ptr<ExprASTNode> array, std::unique_ptr<ExprASTNode> i) {
        return bin(BinOp::Index, std::move(array), std::move(i));
    }

    std::unique_ptr<ExprASTNode> set(std::unique_ptr<ExprASTNode> target, std::unique_ptr<ExprASTNode> value) {
        return bin(BinOp::Assign, std::move(target), std::move(value));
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

void testUnary() {
    expectErrors("!", list(un(UnOp::Not, nullptr)),1);

    expectErrors("!True == False", list(un(UnOp::Not, boolean("True"))),0);
    expectErrors("!False == True", list(un(UnOp::Not, boolean("False"))),0);
    expectErrors("!number is an error", list(un(UnOp::Not, num("1"))),1);
    expectErrors("!string is an error", list(un(UnOp::Not, str("\"a\""))),1);
    expectErrors("!player is an error", list(un(UnOp::Not, var("player"))),1);
    expectErrors("-10", list(un(UnOp::Neg, num("10"))),0);
    expectErrors("!string is an error", list(un(UnOp::Neg, str("\"a\""))),1);
    expectErrors("-player is an error", list(un(UnOp::Neg, var("player"))),1);
    expectErrors("--number", list(un(UnOp::Neg, un(UnOp::Neg, num("10")))),0);
    expectErrors("!!True", list(un(UnOp::Not, un(UnOp::Not, boolean("True")))),0);
}

void testBinary() {
    expectErrors("1 + ", list(bin(BinOp::Add, num("1"), nullptr)),1);
    expectErrors(" + 1", list(bin(BinOp::Add, nullptr, num("1"))),1);

    // addition
    expectErrors("1 + 1", list(bin(BinOp::Add, num("1"), num("1"))),0);
    expectErrors("1 + True", list(bin(BinOp::Add, num("1"), boolean("True"))),1);
    expectErrors("True + 1", list(bin(BinOp::Add, boolean("True"), num("1"))),1);
    expectErrors("'string' + 1", list(bin(BinOp::Add, str("\"a\""), num("1"))),1);
    expectErrors("1 + 'string'", list(bin(BinOp::Add, num("1"), str("\"a\""))),1);
    
    // subtraction
    expectErrors("1 - 1", list(bin(BinOp::Sub, num("1"), num("1"))),0);
    expectErrors("1 - True", list(bin(BinOp::Sub, num("1"), boolean("True"))),1);
    expectErrors("True - 1", list(bin(BinOp::Sub, boolean("True"), num("1"))),1);
    expectErrors("'string' - 1", list(bin(BinOp::Sub, str("\"a\""), num("1"))),1);
    expectErrors("1 - 'string'", list(bin(BinOp::Sub, num("1"), str("\"a\""))),1);

    // multiplication
    expectErrors("1 * 1", list(bin(BinOp::Mul, num("1"), num("1"))),0);
    expectErrors("1 * True", list(bin(BinOp::Mul, num("1"), boolean("True"))),1);
    expectErrors("True * 1", list(bin(BinOp::Mul, boolean("True"), num("1"))),1);
    expectErrors("'string' * 1", list(bin(BinOp::Mul, str("\"a\""), num("1"))),1);
    expectErrors("1 * 'string'", list(bin(BinOp::Mul, num("1"), str("\"a\""))),1);

    // division
    expectErrors("1 / 1", list(bin(BinOp::Div, num("1"), num("1"))),0);
    expectErrors("1 / True", list(bin(BinOp::Div, num("1"), boolean("True"))),1);
    expectErrors("True / 1", list(bin(BinOp::Div, boolean("True"), num("1"))),1);
    expectErrors("'string' / 1", list(bin(BinOp::Div, str("\"a\""), num("1"))),1);
    expectErrors("1 / 'string'", list(bin(BinOp::Div, num("1"), str("\"a\""))),1);

    // modulo
    expectErrors("1 % 1", list(bin(BinOp::Mod, num("1"), num("1"))),0);
    expectErrors("1 % True", list(bin(BinOp::Mod, num("1"), boolean("True"))),1);
    expectErrors("True % 1", list(bin(BinOp::Mod, boolean("True"), num("1"))),1);
    expectErrors("'string' % 1", list(bin(BinOp::Mod, str("\"a\""), num("1"))),1);
    expectErrors("1 % 'string'", list(bin(BinOp::Mod, num("1"), str("\"a\""))),1);
    expectErrors("current_player.location + 1 allowed", list(bin(BinOp::Mod, field(var("current_player"), "location"), num("1"))),0);

    // comparisons
    expectErrors("1 < 3", list(bin(BinOp::LT, num("1"), num("3"))),0);
    expectErrors("3 > 1", list(bin(BinOp::GT, num("3"), num("1"))),0);
    expectErrors("1 <= 3", list(bin(BinOp::LTE, num("1"), num("3"))),0);
    expectErrors("3 >= 1", list(bin(BinOp::GTE, num("3"), num("1"))),0);
    expectErrors("1 > 'string'", list(bin(BinOp::GT, num("1"), str("\"a\""))),1);
    expectErrors("1 <= 'string'", list(bin(BinOp::LTE, num("1"), str("\"a\""))),1);
    expectErrors("1 >= 'string'", list(bin(BinOp::GTE, num("1"), str("\"a\""))),1);
    expectErrors("'string' > 1", list(bin(BinOp::GT, str("\"a\""), num("1"))),1);
    expectErrors("'string' <= 1", list(bin(BinOp::LTE, str("\"a\""), num("1"))),1);
    expectErrors("'string' >= 1", list(bin(BinOp::GTE, str("\"a\""), num("1"))),1);
    expectErrors("player > player", list(bin(BinOp::GT, var("player"), var("player"))),1);
    expectErrors("current_player.location > 10", list(bin(BinOp::GT, field(var("player"), "location"), num("10"))),0);
    expectErrors("10 <= current_player.location", list(bin(BinOp::LTE, num("10"), field(var("player"), "location"))),0);

    // equality
    expectErrors("1 == 1", list(bin(BinOp::EQ, num("1"), num("1"))),0);
    expectErrors("1 == True", list(bin(BinOp::EQ, num("1"), boolean("True"))),1);
    expectErrors("True == 1", list(bin(BinOp::EQ, boolean("True"), num("1"))),1);
    expectErrors("'string' == 1", list(bin(BinOp::EQ, str("\"a\""), num("1"))),1);
    expectErrors("1 == 'string'", list(bin(BinOp::EQ, num("1"), str("\"a\""))),1);
    expectErrors("1 != 1", list(bin(BinOp::DNE, num("1"), num("1"))),0);
    expectErrors("1 != True", list(bin(BinOp::DNE, num("1"), boolean("True"))),1);
    expectErrors("True != 1", list(bin(BinOp::DNE, boolean("True"), num("1"))),1);
    expectErrors("'string' != 1", list(bin(BinOp::DNE, str("\"a\""), num("1"))),1);
    expectErrors("1 != 'string'", list(bin(BinOp::DNE, num("1"), str("\"a\""))),1);
    expectErrors("1 != player", list(bin(BinOp::DNE, num("1"), var("player"))),1);
    expectErrors("current_player.location != 10", list(bin(BinOp::DNE, field(var("player"), "location"), num("10"))),0);
    expectErrors("current_playter.location == 10", list(bin(BinOp::EQ, field(var("player"), "location"), num("10"))),0);

    // logic gates
    expectErrors("True and False", list(bin(BinOp::And, boolean("True"), boolean("False"))),0);
    expectErrors("True or False", list(bin(BinOp::Or, boolean("True"), boolean("False"))),0);
    expectErrors("True and 'False'", list(bin(BinOp::And, boolean("True"), str("\"False\""))),1);
    expectErrors("True or 1", list(bin(BinOp::Or, boolean("True"), num("1"))),1);

    // indexing
    expectErrors("tiles[0]", list(index(var("tiles"), num("0"))),0);
    expectErrors("tiles[0][0]", list(index(index(var("tiles"), num("0")), num("0"))),0);
    expectErrors("18[9]", list(index(num("18"), num("9"))),1);

    // field access
    expectErrors("player.location", list(field(var("player"), "location")),0);
    expectErrors("number has no fields", list(field(num("1"), "location")),1);
    expectErrors("string has no fields", list(field(str("\"a\""), "location")),1);
    expectErrors("boolean has no fields", list(field(boolean("True"), "location")),1);

    // assignment
    expectErrors("x = 1", list(set(var("x"), num("1"))),0);
    expectErrors("declared variable can be used later", list(set(var("x"), num("1")), bin(BinOp::Add, var("x"), num("1"))),0); // x = 1; x + 1
    expectErrors("declared variable keeps it type", list(set(var("x"), num("1")), un(UnOp::Not, var("x"))),1); // x = 1; !x
    expectErrors("reassignment to same type", list(set(var("x"), num("1")), set(var("x"), num("5"))),0); // x = 1; x = 5
    expectErrors("reassignment to different type", list(set(var("x"), num("1")), set(var("x"), str("\"a\""))),1); // x = 1; x = "a"
    expectErrors("assignment of undeclared variable", list(set(var("x"), var("z"))),1); // x = z

}

void run_static_checker_tests() {
    testSymbolTable();
    testChecker();
    testUnary();
    testBinary();
}