/* CardDeck.h - the single deck of 25 cards */

#ifndef CARDDECK_H
#define CARDDECK_H

#include "Card.h"
#include "DeckFactory.h"

class CardDeck : public DeckFactory<Card> {
public:
    static CardDeck& make_CardDeck();
private:
    CardDeck();
};

#endif
