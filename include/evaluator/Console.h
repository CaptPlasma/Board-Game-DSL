#ifndef CONSOLE_H
#define CONSOLE_H

#include <iostream>
#include <string>
#include <vector>


// Plain-text interaction with the player. It takes streams instead of
// using std::cin / std::cout directly so tests can feed in answers and read
// back what was printed.

class Console {
public:
    Console(std::istream& in, std::ostream& out) : in(in), out(out) {}

    // Prints the text followed by a newline.
    void print(const std::string& text);

    // Shows a numbered menu and returns the chosen option's position
    // (0 = first option). Asks again until the answer is valid.
    size_t askChoice(const std::string& prompt, const std::vector<std::string>& options);

    // Asks for a whole number from min to max (inclusive). Asks again until valid.
    int askNumber(const std::string& prompt, int min, int max);

private:
    std::string readLine();  // stops with an error at end of input

    std::istream& in;
    std::ostream& out;
};

#endif
