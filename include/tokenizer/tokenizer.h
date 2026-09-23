#include <string>
#include <string_view>
#include <vector>

enum class TokenType {
    // TODO
    IDENTIFIER, NUMBER, STRING,
    END_OF_FILE, ERROR
};

struct Location {
    int line;
    int column;
};

struct Token {
    TokenType        type;
    std::string_view text;
    Location         location;
};

std::vector<Token> tokenize(const std::string& rawtext);
