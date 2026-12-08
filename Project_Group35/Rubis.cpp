/* Rubis.cpp - implementation of Rubis */

#include "Rubis.h"

/* Private constructor: only RubisDeck can create rubis. */
Rubis::Rubis(int value) : value(value) {}

/* Returns the number of rubies (1-4). */
Rubis::operator int() const {
    return value;
}

/* Prints e.g. "3 rubies". */
std::ostream& operator<<(std::ostream& os, const Rubis& rubis) {
    return os << static_cast<int>(rubis) << " rubies";
}
