/* Rubis.cpp - implementation of Rubis */

#include "Rubis.h"

/* Creates a rubis. Private: only RubisDeck (a friend) can create rubis.
   value: int - the number of rubies (1-4) */
Rubis::Rubis(int value) : value(value) {}

/* Returns: int - the number of rubies (1-4). */
Rubis::operator int() const {
    return value;
}

/* Prints a rubis, e.g. "3 rubies".
   os: std::ostream& - the stream to print to
   rubis: const Rubis& - the rubis to print
   Returns: std::ostream& - the same stream */
std::ostream& operator<<(std::ostream& os, const Rubis& rubis) {
    return os << rubiesText(rubis);
}

/* Returns a ruby count as text with the right plural.
   count: int - the number of rubies
   Returns: std::string - e.g. "1 ruby" or "3 rubies" */
std::string rubiesText(int count) {
    return std::to_string(count) + (count == 1 ? " ruby" : " rubies");
}
