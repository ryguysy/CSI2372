/* Card.cpp - implementation of Card */

#include "Card.h"

#include <cctype>
#include <stdexcept>

namespace {

char animalInitial(FaceAnimal animal) {
    switch (animal) {
    case Crab: return 'C';
    case Penguin: return 'P';
    case Octopus: return 'O';
    case Turtle: return 'T';
    case Walrus: return 'W';
    }
    throw std::invalid_argument("Invalid face animal");
}

char backgroundInitial(FaceBackground background) {
    switch (background) {
    case Red: return 'R';
    case Green: return 'G';
    case Purple: return 'P';
    case Blue: return 'B';
    case Yellow: return 'Y';
    }
    throw std::invalid_argument("Invalid face background");
}

}

Card::Card(FaceAnimal animal, FaceBackground background) : animal(animal), background(background) {}

int Card::getNRows() const {
    return 3;
}

std::string Card::operator()(int row) const {
    const char background = backgroundInitial(this->background);
    const char animal = animalInitial(this->animal);

    switch (row) {
    case 0:
    case 2:
        return std::string(3, background);
    case 1: {
        const char lowerBackground =
            static_cast<char>(std::tolower(static_cast<unsigned char>(background)));
        return std::string(1, lowerBackground) + animal + lowerBackground;
    }
    default:
        throw std::out_of_range("Card row must be between 0 and 2");
    }
}

Card::operator FaceAnimal() const {
    return animal;
}

Card::operator FaceBackground() const {
    return background;
}