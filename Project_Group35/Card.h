/* Card.h - a memory card: one animal on one background colour */

#ifndef CARD_H
#define CARD_H

#include <string>

enum FaceAnimal { Crab, Penguin, Octopus, Turtle, Walrus };
enum FaceBackground { Red, Green, Purple, Blue, Yellow };

class Card {
    friend class CardDeck;
public:
    int getNRows() const;
    std::string operator()(int row) const;
    operator FaceAnimal() const;
    operator FaceBackground() const;
private:
    FaceAnimal animal;
    FaceBackground background;
    Card(FaceAnimal, FaceBackground);
};

#endif
