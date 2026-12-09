/* Card.cpp - implementation of Card */

#include "Card.h"

#include <stdexcept>

namespace {

// Display letters, indexed by the enum value (so no switch is needed).
// Animals are shown in capitals, background colours in lower case.
const char animalInitials[] = { 'C', 'P', 'O', 'T', 'W' };     // FaceAnimal order
const char backgroundInitials[] = { 'r', 'g', 'p', 'b', 'y' }; // FaceBackground order

}

/* Creates a card. Private: only CardDeck (a friend) can create cards.
   animal: FaceAnimal - the animal shown on the card
   background: FaceBackground - the background colour of the card */
Card::Card(FaceAnimal animal, FaceBackground background) : animal(animal), background(background) {}

/* Returns: int - the number of text rows used to display a card (always 3). */
int Card::getNRows() const {
    return 3;
}

/* Returns one row of the card's 3x3 display, e.g. "yyy", "yWy", "yyy".
   row: int - the row to return (0, 1 or 2)
   Returns: std::string - the 3 characters of that row
   Throws: std::out_of_range if row is not 0, 1 or 2 */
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

/* Returns: FaceAnimal - the animal on the card. */
Card::operator FaceAnimal() const {
    return animal;
}

/* Returns: FaceBackground - the background colour of the card. */
Card::operator FaceBackground() const {
    return background;
}
