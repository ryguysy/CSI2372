/* Input.cpp - implementation of the input helpers */

#include "Input.h"

#include <cctype>
#include <iostream>
#include <sstream>
#include <stdexcept>

std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) {
        throw std::runtime_error("Input ended");
    }
    return line;
}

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

bool readYesNo(const std::string& prompt) {
    while (true) {
        const std::string answer = readLine(prompt + " (y/n): ");
        if (answer == "y" || answer == "Y") return true;
        if (answer == "n" || answer == "N") return false;
        std::cout << "Please enter y or n.\n";
    }
}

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

std::string toString(const Position& pos) {
    return std::string(1, static_cast<char>('A' + pos.letter)) + static_cast<char>('1' + pos.number);
}
