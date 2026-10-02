#include <cstdlib>
#include <fstream>
#include <iostream>
#include <random>
#include <sstream>
#include <string>
#include <vector>

#include "core/ast/ASTNode.h"
#include "core/evaluator/Console.h"
#include "core/evaluator/Evaluator.h"
#include "core/evaluator/Game.h"
#include "core/parser/Parser.h"
#include "core/tokenizer/tokenizer.h"


// Plays a board game written in the DSL.
//   my_executable examples/snakes_and_ladders_s
//   my_executable game_file --seed 42      same dice every time
//   my_executable game_file --dump-ast     print the parsed program instead of playing

namespace {

const char* USAGE = "Usage: my_executable <game file> [--seed N] [--dump-ast]\n";

// Returns true if there were no errors in the tokens.
bool reportTokenErrors(const std::vector<Token>& tokens) {
    bool ok = true;
    for (const Token& token : tokens) {
        if (token.type == TokenType::TOKEN_ERROR) {
            std::cerr << "Syntax error at " << token.location.line << ":" << token.location.column << ": "
                      << (token.text.empty() ? "bad indentation" : "unexpected '" + std::string(token.text) + "'")
                      << "\n";
            ok = false;
        }
    }
    return ok;
}

}

int main(int argc, char** argv) {
    std::string path;
    unsigned seed = std::random_device{}();
    bool dumpAst = false;

    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];
        if (arg == "--seed" && i + 1 < argc) {
            char* end = nullptr;
            seed = static_cast<unsigned>(std::strtoul(argv[++i], &end, 10));
            if (*end != '\0') {
                std::cerr << USAGE;
                return 2;
            }
        } else if (arg == "--dump-ast") {
            dumpAst = true;
        } else if (path.empty()) {
            path = arg;
        } else {
            std::cerr << USAGE;
            return 2;
        }
    }
    if (path.empty()) {
        std::cerr << USAGE;
        return 2;
    }

    std::ifstream file(path);
    if (!file.is_open()) {
        std::cerr << "Could not open " << path << "\n";
        return 2;
    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string source = buffer.str();  // the AST points into this, so it must outlive the game

    try {
        std::vector<Token> tokens = Tokenizer::instance().tokenize(source);
        if (!reportTokenErrors(tokens)) return 1;

        std::unique_ptr<ASTNode> ast = Parser().parse(tokens);
        const auto* program = dynamic_cast<const ProgramASTNode*>(ast.get());
        if (program == nullptr) {
            std::cerr << "Could not parse " << path << "\n";
            return 1;
        }

        if (dumpAst) {
            std::cout << *program;
            return 0;
        }

        Console console(std::cin, std::cout);
        Evaluator evaluator(console);
        Game game(evaluator, console, seed);
        game.run(*program);
    } catch (const std::exception& error) {
        // Any error (syntax or while playing) ends up here: print it and stop.
        std::cerr << "Error: " << error.what() << "\n";
        return 1;
    }
    return 0;
}
