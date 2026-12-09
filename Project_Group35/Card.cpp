/* Card.cpp - implementation of Card */

#include "Card.h"

#include <stdexcept>

namespace {

// Display letters, indexed by the enum value (so no switch is needed).
// Animals are shown in capitals, background colours in lower case.
const char animalInitials[] = { 'C', 'P', 'O', 'T', 'W' };     // FaceAnimal order
const char backgroundInitials[] = { 'r', 'g', 'p', 'b', 'y' }; // FaceBackground order

}

// Creates a card from a FaceAnimal and a FaceBackground. Only CardDeck can call this.
Card::Card(FaceAnimal animal, FaceBackground background) : animal(animal), background(background) {}

// Returns the number of display rows of a card (int, always 3).
int Card::getNRows() const {
    return 3;
}

/* Returns one row (int 0, 1 or 2) of the card's 3x3 display as a std::string,
   e.g. "yyy", "yWy", "yyy". Throws std::out_of_range for any other row. */
std::string Card::operator()(int row) const {
    if (row < 0 || row >= getNRows()) {
        throw std::out_of_range("Card row must be between 0 and 2");
    }
    std::string rowString(3, backgroundInitials[background]);
    if (row == 1) {
        rowString[1] = animalInitials[animal]; // animal goes in the centre
    }
    return rowString;
}

// Converts the card to its FaceAnimal.
Card::operator FaceAnimal() const {
    return animal;
}

// Converts the card to its FaceBackground.
Card::operator FaceBackground() const {
    return background;
}
