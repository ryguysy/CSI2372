/* CardDeck.cpp - implementation of CardDeck */

#include "CardDeck.h"

/* Creates one card for every animal/background combination (25 cards).
   Private: use make_CardDeck() instead. */
CardDeck::CardDeck() {
    const FaceAnimal animals[] = { Crab, Penguin, Octopus, Turtle, Walrus };
    const FaceBackground backgrounds[] = { Red, Green, Purple, Blue, Yellow };
    for (FaceAnimal animal : animals) {
        for (FaceBackground background : backgrounds) {
            items.push_back(new Card(animal, background));
        }
    }
}

/* Returns: CardDeck& - the one and only CardDeck (created on the first call). */
CardDeck& CardDeck::make_CardDeck() {
    static CardDeck deck;
    return deck;
}
