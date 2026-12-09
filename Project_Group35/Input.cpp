/* Input.cpp - implementation of the input helpers */

#include "Input.h"

#include <cctype>
#include <iostream>
#include <sstream>
#include <stdexcept>

/* Prints a prompt and reads one line.
   prompt: const std::string& - the text to show
   Returns: std::string - the line typed (without the newline)
   Throws: std::runtime_error if the input has ended */
std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) {
        throw std::runtime_error("Input ended");
    }
    return line;
}

/* Asks until the user types a whole number in a range.
   prompt: const std::string& - the text to show
   min, max: int - the smallest and largest allowed values
   Returns: int - the number typed */
int readInt(const std::string& prompt, int min, int max) {
    while (true) {
        std::istringstream in(readLine(prompt));
        int value;
        char extra;
        if (in >> value && !(in >> extra) && value >= min && value <= max) {
            return value;
        }
        std::cout << "Please enter a number from " << min << " to " << max << ".\n";
    }
}

/* Asks a yes/no question until the user types y or n.
   prompt: const std::string& - the question to show
   Returns: bool - true for y, false for n */
bool readYesNo(const std::string& prompt) {
    while (true) {
        const std::string answer = readLine(prompt + " (y/n): ");
        if (answer == "y" || answer == "Y") return true;
        if (answer == "n" || answer == "N") return false;
        std::cout << "Please enter y or n.\n";
    }
}

/* Asks until the user types a card position such as B4 (not the empty centre C3).
   prompt: const std::string& - the text to show
   Returns: Position - the position typed */
Position readPosition(const std::string& prompt) {
    while (true) {
        const std::string text = readLine(prompt);
        if (text.size() == 2) {
            const int row = std::toupper(static_cast<unsigned char>(text[0])) - 'A';
            const int col = text[1] - '1';
            if (Board::isValidPosition(row, col)) {
                return { static_cast<Letter>(row), static_cast<Number>(col) };
            }
        }
        std::cout << "Please enter a position like B4 (A-E, 1-5, not C3).\n";
    }
}

/* Asks until the user types a position that passes a check.
   prompt: const std::string& - the text to show
   allowed: function taking a Position and returning bool - true if the position may be chosen
   error: const std::string& - the message shown when the position is not allowed
   Returns: Position - the position typed */
Position readPosition(const std::string& prompt,
                      const std::function<bool(const Position&)>& allowed,
                      const std::string& error) {
    while (true) {
        const Position pos = readPosition(prompt);
        if (allowed(pos)) {
            return pos;
        }
        std::cout << error << '\n';
    }
}

/* Converts a position to text.
   pos: const Position& - the position
   Returns: std::string - e.g. "B4" */
std::string toString(const Position& pos) {
    return std::string(1, static_cast<char>('A' + pos.letter)) + static_cast<char>('1' + pos.number);
}
