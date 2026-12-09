/* DeckFactory.h - abstract factory template for a deck of Card or Rubis.
   Template: the method definitions go in this header, so there is no .cpp.
   The deck owns its cards/rubis and deletes them when it is destroyed.
   C: the type of item in the deck (Card or Rubis) */

#ifndef DECKFACTORY_H
#define DECKFACTORY_H

#include <algorithm>
#include <cstddef>
#include <vector>

template <class C>
class DeckFactory {
public:
    /* Pure virtual: makes DeckFactory abstract. Defined below to delete the items. */
    virtual ~DeckFactory() = 0;

    /* Shuffles the cards/rubis still in the deck.
       Uses std::random_shuffle, so the program must be compiled as C++14. */
    void shuffle() {
        std::random_shuffle(items.begin() + next, items.end());
    }

    /* Deals the next card/rubis.
       Returns: C* - the next item, or nullptr if the deck is empty */
    C* getNext() {
        return isEmpty() ? nullptr : items[next++];
    }

    /* Returns: bool - true if there are no more cards/rubis to deal. */
    bool isEmpty() const {
        return next >= items.size();
    }

protected:
    DeckFactory() = default; // only CardDeck/RubisDeck can build a deck
    std::vector<C*> items;   // the cards or rubis in the deck
    std::size_t next = 0;    // index of the next item getNext() returns
};

/* Deletes every card/rubis the deck created. */
template <class C>
DeckFactory<C>::~DeckFactory() {
    for (C* item : items) {
        delete item;
    }
}

#endif
