/* Rubis.cpp - implementation of Rubis */

#include "Rubis.h"

// Creates a rubis worth value (int, 1-4) rubies. Only RubisDeck can call this.
Rubis::Rubis(int value) : value(value) {}

// Converts the rubis to its number of rubies (int).
Rubis::operator int() const {
    return value;
}

// Prints the rubis to os, e.g. "3 rubies", and returns os.
std::ostream& operator<<(std::ostream& os, const Rubis& rubis) {
    return os << rubiesText(rubis);
}

// Returns count (int) as a std::string with the right plural, e.g. "1 ruby" or "3 rubies".
std::string rubiesText(int count) {
    return std::to_string(count) + (count == 1 ? " ruby" : " rubies");
}
