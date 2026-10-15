#include "core/tokenizer/tokenizer.h"
#include "core/parser/Parser.h"
#include "core/static_checker/staticChecker.h"
#include "core/evaluator/Game.h"

#include "core/ast/ErrorDumpASTVisitor.h"

#include <iostream>
#include <fstream>
#include <sstream>
std::string pathToString(std::string filepath) {
    std::ifstream file(filepath);

    if (!file.is_open()) {
        std::cerr << "Could not open file at path: " << filepath << std::endl;
        return "";
    }

    std::stringstream buffer;
    buffer << file.rdbuf();

    file.close();

    return buffer.str();
}

int main (int argc, char* argv[]) {
    std::string raw_code;

    if (argc > 1) {
        raw_code = pathToString(argv[1]);
    } else {
        raw_code = std::string((std::istreambuf_iterator<char>(std::cin)), std::istreambuf_iterator<char>());
    }

    try {
        std::unique_ptr<ProgramASTNode> program = Parser().parse(Tokenizer().tokenize(raw_code));

        ErrorDumpASTVisitor visitor(std::cout);
        const_cast<ProgramASTNode&>(*program).accept(visitor);

        StaticChecker checker = StaticChecker();
        checker.check(*program);
        std::vector<SemanticError> errors = checker.getErrors();
        for (SemanticError e : errors) {
            std::cout << e;
        }


        Console console(std::cin, std::cout);
        Evaluator evaluator(console);
        Game game(evaluator, console, rand());

        game.run(*program);
    } catch (const std::exception& e) {
        std::cerr << "DSL Error: " << e.what() << "\n";
        return 1;
    }
}
