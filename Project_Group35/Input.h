/* Input.h - helper functions to read and check what the user types */

#ifndef INPUT_H
#define INPUT_H

#include <functional>
#include <string>
#include "Board.h"

/* Prints the prompt and returns the line typed. Throws std::runtime_error if input ends. */
std::string readLine(const std::string& prompt);

/* Asks until the user types a whole number between min and max. */
int readInt(const std::string& prompt, int min, int max);

/* Asks until the user types y or n. Returns true for y. */
bool readYesNo(const std::string& prompt);

/* Asks until the user types a card position such as B4. */
Position readPosition(const std::string& prompt);

/* Asks until the user types a position for which allowed(position) is true.
   Prints the error message when the position is not allowed. */
Position readPosition(const std::string& prompt,
                      const std::function<bool(const Position&)>& allowed,
                      const std::string& error);

/* Converts a position to text, e.g. "B4". */
std::string toString(const Position&);

#endif
