#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "Tester.hpp"
#include "core/evaluator/Console.h"
#include "core/evaluator/Evaluator.h"
#include "core/evaluator/Game.h"
#include "core/parser/Parser.h"
#include "core/tokenizer/tokenizer.h"

// AST building Helpers Example:
//     x = 2 + 3          assign(var("x"), bin(Op::Add, num("2"), num("3")))

// Only testExampleFile actually uses the parser, rest make custom example ASTs.

namespace {

const std::string CATEGORY = "Evaluator";

using Op = BinaryExprASTNode::Operation;
using Expr = std::unique_ptr<ExprASTNode>;
using Stmt = std::unique_ptr<ASTNode>;
using Block = std::unique_ptr<CodeBlockASTNode>;


// Helpers for building ASTs for tests.

Expr num(const char* text) {
    return std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::Number, text);
}

Expr str(const char* text) {
    return std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::String, text);
}

Expr boolean(bool value) {
    return std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::Boolean, value ? "True" : "False");
}

Expr var(const char* name, size_t line = 0, size_t column = 0) {
    SourceLocation location;
    location.line = line;
    location.column = column;
    return std::make_unique<VariableExprASTNode>(name, location);
}

Expr bin(Op op, Expr left, Expr right) {
    return std::make_unique<BinaryExprASTNode>(op, std::move(left), std::move(right));
}

Expr not_(Expr child) {
    return std::make_unique<UnaryExprASTNode>(UnaryExprASTNode::Operation::Not, std::move(child));
}

Expr assign(Expr target, Expr value) { return bin(Op::Assign, std::move(target), std::move(value)); }
Expr field(Expr object, const char* name) { return bin(Op::Field, std::move(object), var(name)); }
Expr item(Expr list, Expr index) { return bin(Op::Index, std::move(list), std::move(index)); }

template <typename... Args>
Expr call(Expr function, Args... args) {
    std::vector<Expr> params;
    (params.push_back(std::move(args)), ...);
    return std::make_unique<CallExprASTNode>(std::move(function), std::move(params));
}

template <typename... Args>
Block block(Args... statements) {
    std::vector<Stmt> body;
    (body.push_back(std::move(statements)), ...);
    return std::make_unique<CodeBlockASTNode>(std::move(body));
}

template <typename... Args>
std::unique_ptr<ProgramASTNode> program(Args... statements) {
    std::vector<Stmt> body;
    (body.push_back(std::move(statements)), ...);
    return std::make_unique<ProgramASTNode>(std::move(body));
}

Expr func(std::vector<const char*> paramNames, Block body) {
    std::vector<Expr> params;
    for (const char* name : paramNames) {
        params.push_back(std::make_unique<VariableExprASTNode>(name));
    }
    return std::make_unique<FunctionExprASTNode>(std::move(params), std::move(body));
}

Stmt ifThen(Expr condition, Block body) {
    return std::make_unique<ConditionalASTNode>(std::move(condition), std::move(body), nullptr);
}

Stmt ifElse(Expr condition, Block body, Block alternative) {
    return std::make_unique<ConditionalASTNode>(std::move(condition), std::move(body), std::move(alternative));
}

Stmt whileLoop(Expr condition, Block body) {
    return std::make_unique<LoopASTNode>(std::move(condition), std::move(body));
}

Stmt forEach(const char* name, Expr list, Block body) {
    return std::make_unique<ForEachASTNode>(
        std::make_unique<VariableExprASTNode>(name), std::move(list), std::move(body));
}

template <typename... Args>
Expr array(Args... members) {
    std::vector<Expr> items;
    (items.push_back(std::move(members)), ...);
    return std::make_unique<ArrayExprASTNode>(std::move(items));
}

Stmt ret(Expr value) { return std::make_unique<ReturnASTNode>(std::move(value)); }
Stmt brk() { return std::make_unique<BreakASTNode>(); }

template <typename... Bodies>
Stmt options(const char* prompt, std::vector<const char*> labels, Bodies... bodies) {
    std::vector<std::unique_ptr<LiteralExprASTNode>> optionLiterals;
    for (const char* label : labels) {
        optionLiterals.push_back(std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::String, label));
    }
    std::vector<Block> optionBodies;
    (optionBodies.push_back(std::move(bodies)), ...);

    return std::make_unique<OptionASTNode>(
        nullptr,
        std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::String, prompt),
        std::move(optionLiterals), std::move(optionBodies));
}






















// An evaluator whose input is the given text and whose output is captured.
struct Session {
    std::istringstream input;
    std::ostringstream output;
    Console console;
    Evaluator evaluator;

    explicit Session(const std::string& inputText = "")
        : input(inputText), console(input, output), evaluator(console) {}
};

// A Session with the board game builtins and globals installed.
struct GameSession : Session {
    Game game;

    explicit GameSession(const std::string& inputText = "", unsigned seed = 1)
        : Session(inputText), game(evaluator, console, seed) {}
};














// Checking results helpers

void checkNumber(const std::string& name, double actual, double expected) {
    Tester::instance().expect_equal<double>(CATEGORY, actual, expected, name);
}

void checkText(const std::string& name, const std::string& actual, const std::string& expected) {
    Tester::instance().expect_equal<std::string>(CATEGORY, actual, expected, name);
}

void checkTrue(const std::string& name, bool condition) {
    Tester::instance().expect_equal<bool>(CATEGORY, condition, true, name);
}

bool contains(const std::string& text, const std::string& part) {
    return text.find(part) != std::string::npos;
}

double globalNumber(Session& session, const std::string& name) {
    return session.evaluator.getGlobal(name).asNumber();
}

// Runs the node and returns the error message, or "no error".
std::string errorFrom(Session& session, const ASTNode& node) {
    try {
        session.evaluator.execute(node);
    } catch (const std::runtime_error& error) {
        return error.what();
    }
    return "no error";
}

// Plays the program and returns the error message, or "no error".
std::string gameErrorFrom(GameSession& session, const ProgramASTNode& code) {
    try {
        session.game.run(code);
    } catch (const std::runtime_error& error) {
        return error.what();
    }
    return "no error";
}










// Test programs

void testArithmeticAndStrings() {
    Session session;
    auto code = program(
        assign(var("sum"),  bin(Op::Add, num("2"), bin(Op::Mul, num("3"), num("4")))),     // 2 + (3 * 4)
        assign(var("quot"), bin(Op::Div, bin(Op::Sub, num("10"), num("4")), num("3"))),    // (10 - 4) / 3
        assign(var("rem"),  bin(Op::Mod, num("7"), num("4"))),
        assign(var("neg"),  std::make_unique<UnaryExprASTNode>(UnaryExprASTNode::Operation::Neg, num("5"))),
        assign(var("decimal"), bin(Op::Add, num("0.5"), num("0.25"))),
        assign(var("text"), bin(Op::Add, str("Rolled "), num("6")))
    );
    session.evaluator.execute(*code);

    checkNumber("2 + 3 * 4", globalNumber(session, "sum"), 14);
    checkNumber("(10 - 4) / 3", globalNumber(session, "quot"), 2);
    checkNumber("7 % 4", globalNumber(session, "rem"), 3);
    checkNumber("-5", globalNumber(session, "neg"), -5);
    checkNumber("0.5 + 0.25", globalNumber(session, "decimal"), 0.75);
    checkText("string + number joins as text", session.evaluator.getGlobal("text").asString(), "Rolled 6");
}

void testComparisonsAndLogic() {
    Session session;
    auto code = program(
        assign(var("lt"),   bin(Op::LT, num("3"), num("4"))),
        assign(var("gte"),  bin(Op::GTE, num("3"), num("4"))),
        assign(var("same"), bin(Op::EQ, str("a"), str("a"))),
        assign(var("diff"), bin(Op::DNE, num("1"), str("1"))),          // different types are just unequal
        assign(var("both"), bin(Op::And, boolean(true), not_(boolean(false)))),
        // The right side would be an error, but must not be evaluated:
        assign(var("shortAnd"), bin(Op::And, boolean(false), var("missing"))),
        assign(var("shortOr"),  bin(Op::Or, boolean(true), var("missing"))),
        assign(var("isNone"),   bin(Op::EQ, var("none"), var("None")))
    );
    session.evaluator.execute(*code);

    checkTrue("3 < 4", session.evaluator.getGlobal("lt").asBool());
    checkTrue("3 >= 4 is False", !session.evaluator.getGlobal("gte").asBool());
    checkTrue("\"a\" == \"a\"", session.evaluator.getGlobal("same").asBool());
    checkTrue("1 != \"1\"", session.evaluator.getGlobal("diff").asBool());
    checkTrue("True && !False", session.evaluator.getGlobal("both").asBool());
    checkTrue("False && <error> short-circuits", !session.evaluator.getGlobal("shortAnd").asBool());
    checkTrue("True || <error> short-circuits", session.evaluator.getGlobal("shortOr").asBool());
    checkTrue("none == None", session.evaluator.getGlobal("isNone").asBool());
}

void testIfElseAndLoops() {
    Session session;
    auto code = program(
        assign(var("x"), num("1")),
        ifElse(bin(Op::GT, var("x"), num("5")),
               block(assign(var("branch"), num("100"))),
               block(assign(var("branch"), num("200")))),
        ifThen(bin(Op::EQ, var("x"), num("99")),
               block(assign(var("skipped"), num("1")))),                  // no else (nullptr alternative)
        ifElse(boolean(false),
               block(assign(var("never"), num("1"))),
               block()),                                                  // empty else block, as the parser produces
        assign(var("i"), num("0")),
        whileLoop(boolean(true), block(
            assign(var("i"), bin(Op::Add, var("i"), num("1"))),
            ifThen(bin(Op::EQ, var("i"), num("5")), block(brk()))
        ))
    );
    session.evaluator.execute(*code);

    checkNumber("else branch runs", globalNumber(session, "branch"), 200);
    checkTrue("if without else, false condition", !session.evaluator.hasGlobal("skipped"));
    checkTrue("if with an empty else block", !session.evaluator.hasGlobal("never"));
    checkNumber("while loop with break", globalNumber(session, "i"), 5);
}

void testForEach() {
    Session session;
    auto code = program(
        assign(var("sum"), num("0")),
        forEach("n", array(num("1"), num("2"), num("3")), block(
            assign(var("sum"), bin(Op::Add, var("sum"), var("n"))))),
        assign(var("seen"), num("0")),
        forEach("n", array(num("1"), num("2"), num("3")), block(
            ifThen(bin(Op::EQ, var("n"), num("2")), block(brk())),
            assign(var("seen"), bin(Op::Add, var("seen"), num("1"))))),
        assign(var("empty"), num("0")),
        forEach("n", array(), block(assign(var("empty"), num("1"))))
    );
    session.evaluator.execute(*code);

    checkNumber("foreach visits every item", globalNumber(session, "sum"), 6);
    checkNumber("foreach with break", globalNumber(session, "seen"), 1);
    checkNumber("foreach over an empty list", globalNumber(session, "empty"), 0);

    Session bad;
    auto notAList = program(forEach("n", num("5"), block()));
    checkTrue("foreach over a number", contains(errorFrom(bad, *notAList), "Expected an object"));
}

// foreach through the real parser: give every player a field, which changes the real players.
void testForEachSetsPlayerFields() {
    std::string source =
        "settings.min_players = 2\n"
        "settings.max_players = 2\n"
        "board.num_tiles = 5\n"
        "gameloop = func():\n"
        "    foreach player in players:\n"
        "        player.coins = 3\n"
        "    print(\"coins\", players[1].coins, players[2].coins)\n"
        "    win()\n";
    std::unique_ptr<ASTNode> ast = Parser().parse(Tokenizer::instance().tokenize(source));
    const auto* code = dynamic_cast<const ProgramASTNode*>(ast.get());
    checkTrue("foreach program parses", code != nullptr);
    if (code == nullptr) return;

    GameSession session;
    checkText("foreach program plays without errors", gameErrorFrom(session, *code), "no error");
    checkTrue("foreach sets a field on every player", contains(session.output.str(), "coins 3 3"));
}

// default_player through the real parser: every player starts with its fields,
// but each player gets their own copy.
void testDefaultPlayer() {
    std::string source =
        "settings.min_players = 2\n"
        "settings.max_players = 2\n"
        "board.num_tiles = 5\n"
        "default_player.money = 100\n"
        "default_player.location = tiles[3]\n"
        "gameloop = func():\n"
        "    players[1].money = players[1].money - 30\n"
        "    print(\"money\", players[1].money, players[2].money)\n"
        "    win()\n";
    std::unique_ptr<ASTNode> ast = Parser().parse(Tokenizer::instance().tokenize(source));
    const auto* code = dynamic_cast<const ProgramASTNode*>(ast.get());
    checkTrue("default_player program parses", code != nullptr);
    if (code == nullptr) return;

    GameSession session;
    checkText("default_player program plays without errors", gameErrorFrom(session, *code), "no error");
    checkTrue("default_player fields are copied, not shared", contains(session.output.str(), "money 70 100"));
    checkTrue("default_player.location sets the starting tile", contains(session.output.str(), "[3 P1 P2]"));
}

// tile.alias replaces the tile's number in the output; tile.color colours it.
void testTileAliasAndColor() {
    auto play = [](const std::string& source) {
        std::unique_ptr<ASTNode> ast = Parser().parse(Tokenizer::instance().tokenize(source));
        GameSession session;
        std::string error = gameErrorFrom(session, *dynamic_cast<const ProgramASTNode*>(ast.get()));
        return error == "no error" ? session.output.str() : error;
    };
    std::string game =
        "settings.max_players = 1\n"
        "board.num_tiles = 5\n"
        "tiles[3].alias = \"Jail\"\n"
        "tiles[3].color = \"red\"\n"
        "tiles[4].color = \"blue\"\n"
        "gameloop = func():\n"
        "    advance(2)\n"
        "    win()\n";
    std::string output = play(game);
    checkTrue("board shows the alias instead of the number", contains(output, "[Jail]"));
    checkTrue("move message uses the alias", contains(output, "moves 2 to \033[31mJail\033[0m"));
    checkTrue("colored tile with alias", contains(output, "\033[31m[Jail]\033[0m"));
    checkTrue("colored tile without alias", contains(output, "\033[34m[4]\033[0m"));
    checkTrue("tile without color is plain", contains(output, "[1 P1] [2]"));

    std::string badColor = play("settings.max_players = 1\nboard.num_tiles = 2\ntiles[2].color = \"pink\"\n"
                                "gameloop = func():\n    win()\n");
    checkTrue("unknown color is an error", contains(badColor, "unknown color 'pink'"));
}

void testFunctions() {
    Session session;
    auto code = program(
        assign(var("add"), func({"a", "b"}, block(ret(bin(Op::Add, var("a"), var("b")))))),
        assign(var("sum"), call(var("add"), num("2"), num("3"))),

        // factorial: recursion, early return
        assign(var("fact"), func({"n"}, block(
            ifThen(bin(Op::LTE, var("n"), num("1")), block(ret(num("1")))),
            ret(bin(Op::Mul, var("n"), call(var("fact"), bin(Op::Sub, var("n"), num("1")))))
        ))),
        assign(var("factorial"), call(var("fact"), num("5"))),

        // functions can change globals; new variables inside a function stay local
        assign(var("counter"), num("0")),
        assign(var("bump"), func({}, block(
            assign(var("counter"), bin(Op::Add, var("counter"), num("1"))),
            assign(var("temp"), num("42"))
        ))),
        call(var("bump")),
        call(var("bump")),

        // no return statement gives none
        assign(var("nothing"), call(var("bump")))
    );
    session.evaluator.execute(*code);

    checkNumber("add(2, 3)", globalNumber(session, "sum"), 5);
    checkNumber("factorial(5)", globalNumber(session, "factorial"), 120);
    checkNumber("function updates a global", globalNumber(session, "counter"), 3);
    checkTrue("function local does not leak", !session.evaluator.hasGlobal("temp"));
    checkText("no return gives none", session.evaluator.getGlobal("nothing").toString(), "none");
}

void testObjectsAndLists() {
    Session session;

    ObjectPtr thing = std::make_shared<Object>();
    thing->setField("score", Value::number(1));
    ObjectPtr list = std::make_shared<Object>();
    list->addItem(Value::number(10));
    list->addItem(Value::number(20));
    session.evaluator.defineGlobal("thing", Value::object(thing));
    session.evaluator.defineGlobal("list", Value::object(list));

    auto code = program(
        assign(field(var("thing"), "score"), bin(Op::Add, field(var("thing"), "score"), num("4"))),
        assign(field(var("thing"), "brandNew"), str("hi")),
        assign(var("second"), item(var("list"), num("2"))),
        assign(item(var("list"), num("1")), num("99"))
    );
    session.evaluator.execute(*code);

    checkNumber("thing.score = thing.score + 4", thing->getField("score").asNumber(), 5);
    checkText("assigning a new field creates it", thing->getField("brandNew").asString(), "hi");
    checkNumber("list[2] reads (numbered from 1)", globalNumber(session, "second"), 20);
    checkNumber("list[1] = 99 writes", list->getItem(1).asNumber(), 99);
}

void testRuntimeErrors() {
    {
        Session session;
        auto code = program(assign(var("y"), var("missing", 3, 7)));
        checkText("unknown variable, with line:column", errorFrom(session, *code), "line 3, column 7: Unknown variable 'missing'");
    }
    {
        Session session;
        auto code = program(assign(var("y"), var("missing")));
        checkText("error without a location has no prefix", errorFrom(session, *code), "Unknown variable 'missing'");
    }
    {
        Session session;
        auto code = program(bin(Op::Div, num("1"), num("0")));
        checkText("divide by zero", errorFrom(session, *code), "Cannot divide by zero");
    }
    {
        Session session;
        auto code = program(call(num("5")));
        checkText("calling a number", errorFrom(session, *code), "Cannot call a number like a function");
    }
    {
        Session session;
        auto code = program(ifThen(num("1"), block(num("2"))));
        checkTrue("non-bool condition", contains(errorFrom(session, *code), "Expected True or False"));
    }
    {
        Session session;
        auto code = program(bin(Op::Sub, str("a"), num("1")));
        checkTrue("string minus number", contains(errorFrom(session, *code), "Expected a number"));
    }
    {
        Session session;
        session.evaluator.defineGlobal("list", Value::object(std::make_shared<Object>()));
        auto code = program(item(var("list"), num("1")));
        checkTrue("index out of range", contains(errorFrom(session, *code), "out of range"));
    }
    {
        Session session;
        session.evaluator.defineGlobal("thing", Value::object(std::make_shared<Object>()));
        auto code = program(field(var("thing"), "nope"));
        checkTrue("missing field", contains(errorFrom(session, *code), "no field called 'nope'"));
    }
    {
        Session session;
        auto code = program(
            assign(var("f"), func({"a"}, block(ret(var("a"))))),
            call(var("f"))
        );
        checkTrue("wrong number of arguments", contains(errorFrom(session, *code), "takes 1 argument(s) but was given 0"));
    }
    {
        Session session;
        auto code = program(brk());
        checkTrue("break outside a loop", contains(errorFrom(session, *code), "'break' can only be used inside a loop"));
    }
    {
        Session session;
        auto code = program(
            assign(var("f"), func({}, block(brk()))),
            whileLoop(boolean(true), block(call(var("f"))))   // f's break must not escape into this loop
        );
        checkTrue("break does not escape a function", contains(errorFrom(session, *code), "'break' can only be used inside a loop"));
    }
    {
        Session session;
        auto code = program(assign(var("f"), func({}, block(call(var("f"))))), call(var("f")));
        checkTrue("endless recursion is stopped", contains(errorFrom(session, *code), "Too many nested function calls"));
    }
    {
        Session session;
        std::vector<Expr> badParams;
        badParams.push_back(num("5"));   // func(5): ...
        auto code = program(
            assign(var("f"), std::make_unique<FunctionExprASTNode>(std::move(badParams), block(ret(num("1"))))),
            call(var("f"), num("1"))
        );
        checkTrue("parameter that is not a name", contains(errorFrom(session, *code), "must be plain names"));
    }
    {
        Session session;
        auto code = program(assign(num("3"), num("4")));
        checkTrue("cannot assign to a literal", contains(errorFrom(session, *code), "Cannot assign"));
    }
}

void testOptions() {
    {
        Session session("2\n");
        auto code = program(options("Pick one", {"A", "B"},
            block(assign(var("picked"), num("1"))),
            block(assign(var("picked"), num("2")))));
        session.evaluator.execute(*code);

        checkNumber("option 2 runs the second body", globalNumber(session, "picked"), 2);
        checkTrue("menu is printed", contains(session.output.str(), "1) A") && contains(session.output.str(), "2) B"));
    }
    {
        Session session("abc\n3\n1\n");
        auto code = program(options("Pick one", {"A", "B"},
            block(assign(var("picked"), num("1"))),
            block(assign(var("picked"), num("2")))));
        session.evaluator.execute(*code);

        checkNumber("invalid answers are asked again", globalNumber(session, "picked"), 1);
        checkTrue("invalid answer shows a hint", contains(session.output.str(), "Please enter"));
    }
    {
        Session session("");
        auto code = program(options("Pick one", {"A"}, block(assign(var("picked"), num("1")))));
        checkTrue("running out of input is an error", contains(errorFrom(session, *code), "Input ended"));
    }
}

// Example game tests. Using a mini "Snakes and Ladders" style program.

//   board.num_tiles = 16
//   tiles[7].on_land = func(): current_player.location = tiles[3]
//   gameloop = func():
//       advance(3)
//       if current_player.location == tiles[16]: win()

Stmt setTileEvent(const char* tileNumber, const char* eventName, Block handler) {
    return assign(field(item(var("tiles"), num(tileNumber)), eventName), func({}, std::move(handler)));
}

Expr onTile16() {
    return bin(Op::EQ, field(var("current_player"), "location"), item(var("tiles"), num("16")));
}

void testSinglePlayerGame() {
    GameSession session;
    auto code = program(
        assign(field(var("settings"), "title"), str("Test Game")),
        assign(field(var("settings"), "max_players"), num("1")),       // one player, so no "how many?" prompt
        assign(field(var("board"), "num_tiles"), num("16")),
        assign(var("passes"), num("0")),

        // A snake on 7 sends you back to 3. Tile 5 counts how often it is walked over.
        setTileEvent("7", "on_land", block(
            assign(field(var("current_player"), "location"), item(var("tiles"), num("3"))))),
        setTileEvent("5", "on_pass", block(
            assign(var("passes"), bin(Op::Add, var("passes"), num("1"))))),

        assign(var("gameloop"), func({}, block(
            call(var("advance"), num("3")),
            ifThen(onTile16(), block(call(var("win"))))
        )))
    );
    session.game.run(*code);
    std::string output = session.output.str();

    checkTrue("title is shown", contains(output, "=== Test Game ==="));
    checkTrue("board is drawn in rows of 10", contains(output, "[1 P1] [2] [3] [4] [5] [6] [7] [8] [9] [10]\n[11]"));
    checkTrue("advance() says where the player went", contains(output, "Player 1 moves 3 to tile 4"));
    checkTrue("player wins", contains(output, "Player 1 wins!"));
    checkNumber("on_pass fires only for tiles walked over", globalNumber(session, "passes"), 2);
    // 16 is reached by walking off the end of the board: the extra steps are lost.
    checkTrue("final tile is tile 16",
        session.evaluator.getGlobal("players").asObject()->getItem(1).asObject()
            ->getField("location").asObject()
        == session.evaluator.getGlobal("tiles").asObject()->getItem(16).asObject());
}

// The same program as examples/snakes_and_ladders_s, built by hand:
// a ladder on 2, a snake on 6, and tile 16 wrapping back around to tile 1.
void testSampleSnakesAndLaddersProgram() {
    GameSession session("1\n", 3);   // answers "1" to "How many players?"
    auto code = program(
        assign(field(var("settings"), "title"), str("4x4 Snakes and Ladders")),
        assign(field(var("settings"), "min_players"), num("1")),
        assign(field(var("settings"), "max_players"), num("4")),
        assign(field(var("board"), "num_tiles"), num("16")),
        setTileEvent("2", "on_land", block(
            assign(field(var("current_player"), "location"), item(var("tiles"), num("7"))))),
        setTileEvent("6", "on_land", block(
            assign(field(var("current_player"), "location"), item(var("tiles"), num("3"))))),
        assign(field(item(var("tiles"), num("16")), "next_tile"), num("1")),
        assign(var("gameloop"), func({}, block(
            call(var("advance"), call(var("random"), num("6"))),
            ifElse(onTile16(), block(call(var("win"))), block())      // the parser gives "if" an empty else block
        )))
    );
    session.game.run(*code);
    std::string output = session.output.str();

    // Random dice, so the exact steps are not known. However, it must be a valid game that ends.
    checkTrue("sample: title is shown", contains(output, "=== 4x4 Snakes and Ladders ==="));
    checkTrue("sample: asks for 1-4 players", contains(output, "How many players? (1-4)"));
    checkTrue("sample: the player eventually wins", contains(output, "Player 1 wins!"));
}

void testTwoPlayersTakeTurns() {
    GameSession session("2\n");
    auto code = program(
        assign(field(var("board"), "num_tiles"), num("16")),
        assign(var("gameloop"), func({}, block(
            call(var("advance"), num("8")),
            ifThen(onTile16(), block(call(var("win"))))
        )))
    );
    session.game.run(*code);
    std::string output = session.output.str();

    // P1: 1 -> 9, P2: 1 -> 9, P1: 9 -> 16 and wins.
    checkTrue("asks how many players", contains(output, "How many players? (1-4)"));
    checkTrue("player 2 gets a turn", contains(output, "--- Player 2's turn ---"));
    checkTrue("player 1 wins on their second turn", contains(output, "Player 1 wins!"));
    checkTrue("player 2 does not win", !contains(output, "Player 2 wins!"));
}

void testEndTurn() {
    GameSession session;
    auto code = program(
        assign(field(var("settings"), "max_players"), num("1")),
        assign(field(var("board"), "num_tiles"), num("3")),
        assign(var("turns"), num("0")),

        // Turns 1 and 2 stop at endturn() (so the divide by zero never runs). Turn 3 wins.
        assign(var("gameloop"), func({}, block(
            assign(var("turns"), bin(Op::Add, var("turns"), num("1"))),
            ifThen(bin(Op::EQ, var("turns"), num("3")), block(call(var("win")))),
            call(var("endturn")),
            bin(Op::Div, num("1"), num("0"))
        )))
    );
    session.game.run(*code);

    checkNumber("endturn() ends the turn early", globalNumber(session, "turns"), 3);
}

void testPrint() {
    GameSession session;
    auto code = program(
        assign(field(var("settings"), "max_players"), num("1")),
        assign(field(var("board"), "num_tiles"), num("5")),
        assign(var("gameloop"), func({}, block(
            call(var("print"), str("Rolled"), num("4"), boolean(true)),
            call(var("win"))
        )))
    );
    session.game.run(*code);

    checkTrue("print() joins values with spaces", contains(session.output.str(), "Rolled 4 True"));
}

// examples/snakes_and_ladders_s, run through the tokenizer and parser.
void testExampleFile() {
    std::string source = Tester::instance().pathToString("examples/snakes_and_ladders_s");
    std::unique_ptr<ASTNode> ast = Parser().parse(Tokenizer::instance().tokenize(source));
    const auto* code = dynamic_cast<const ProgramASTNode*>(ast.get());
    checkTrue("example file parses", code != nullptr);
    if (code == nullptr) return;

    GameSession session("2\n", 7);   // 2 players
    std::string error = gameErrorFrom(session, *code);
    checkText("example file plays without errors", error, "no error");
    checkTrue("example file: somebody wins", contains(session.output.str(), " wins!"));
}

void testRandom() {
    auto rollWithSeed = [](unsigned seed) {
        GameSession session("", seed);
        auto code = program(
            assign(field(var("settings"), "max_players"), num("1")),
            assign(field(var("board"), "num_tiles"), num("2")),
            assign(var("roll"), num("0")),
            assign(var("gameloop"), func({}, block(
                assign(var("roll"), call(var("random"), num("6"))),
                call(var("win"))
            )))
        );
        session.game.run(*code);
        return globalNumber(session, "roll");
    };

    double first = rollWithSeed(42);
    checkTrue("random(6) is between 1 and 6", first >= 1 && first <= 6);
    checkNumber("the same seed gives the same roll", rollWithSeed(42), first);
}

void testGameSetupErrors() {
    {
        GameSession session;
        auto code = program(assign(var("x"), num("1")));
        checkTrue("game without tiles", contains(gameErrorFrom(session, *code), "no tiles"));
    }
    {
        GameSession session;
        auto code = program(assign(field(var("board"), "num_tiles"), num("5")));
        checkTrue("game without gameloop", contains(gameErrorFrom(session, *code), "needs a gameloop"));
    }
    {
        GameSession session;
        auto code = program(assign(field(var("board"), "num_tiles"), num("0")));
        checkTrue("bad num_tiles", contains(gameErrorFrom(session, *code), "num_tiles must be a whole number"));
    }
    {
        GameSession session;
        auto code = program(call(var("win")));
        checkTrue("win() during setup", contains(gameErrorFrom(session, *code), "only be used while the game is running"));
    }
    {
        GameSession session;
        auto code = program(
            assign(field(var("settings"), "max_players"), num("1")),
            assign(field(var("board"), "num_tiles"), num("5")),
            // A tile number instead of tiles[3]
            assign(var("gameloop"), func({}, block(
                assign(field(var("current_player"), "location"), num("3")),
                call(var("advance"), num("1"))
            )))
        );
        checkTrue("location that is not a tile", contains(gameErrorFrom(session, *code), "location must be a tile"));
    }
}

}

void run_evaluator_tests() {
    testArithmeticAndStrings();
    testComparisonsAndLogic();
    testIfElseAndLoops();
    testForEach();
    testForEachSetsPlayerFields();
    testDefaultPlayer();
    testTileAliasAndColor();
    testFunctions();
    testObjectsAndLists();
    testRuntimeErrors();
    testOptions();
    testSinglePlayerGame();
    testSampleSnakesAndLaddersProgram();
    testTwoPlayersTakeTurns();
    testEndTurn();
    testPrint();
    testExampleFile();
    testRandom();
    testGameSetupErrors();
}
