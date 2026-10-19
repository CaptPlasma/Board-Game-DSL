#include "core/evaluator/Console.h"

#include <cstdlib>
#include <stdexcept>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#endif

Console::Console(std::istream& in, std::ostream& out) : in(in), out(out) {
#ifdef _WIN32
    // The older Windows console shows colour codes (used for tile colours) as
    // junk characters unless they are switched on.
    if (&out == &std::cout) {
        HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
        DWORD mode = 0;
        if (GetConsoleMode(handle, &mode)) {
            SetConsoleMode(handle, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
        }
    }
#endif
}

namespace {

// Removes spaces, tabs and carriage returns from both ends.
std::string trim(const std::string& text) {
    const char* whitespace = " \t\r\n";
    size_t first = text.find_first_not_of(whitespace);
    if (first == std::string::npos) return "";
    size_t last = text.find_last_not_of(whitespace);
    return text.substr(first, last - first + 1);
}

// Reads a whole number like "12" or "-3". Returns false for anything else.
bool parseWholeNumber(const std::string& text, int& number) {
    if (text.empty()) return false;
    char* end = nullptr;
    long value = std::strtol(text.c_str(), &end, 10);
    if (*end != '\0') return false;
    number = static_cast<int>(value);
    return true;
}

}




void Console::print(const std::string& text) {
    out << text << "\n";
}

std::string Console::readLine() {
    std::string line;
    if (!std::getline(in, line)) throw std::runtime_error("Input ended while waiting for an answer");
    return trim(line);
}

int Console::askNumber(const std::string& prompt, int min, int max) {
    while (true) {
        out << prompt << " (" << min << "-" << max << "): " << std::flush;

        int number = 0;
        if (parseWholeNumber(readLine(), number) && number >= min && number <= max) {
            return number;
        }
        print("Please enter a whole number from " + std::to_string(min) + " to " + std::to_string(max) + ".");
    }
}

size_t Console::askChoice(const std::string& prompt, const std::vector<std::string>& options) {
    print(prompt);
    for (size_t i = 0; i < options.size(); i++) {
        print("  " + std::to_string(i + 1) + ") " + options[i]);
    }
    int choice = askNumber("Your choice", 1, static_cast<int>(options.size()));
    return static_cast<size_t>(choice - 1);
}
