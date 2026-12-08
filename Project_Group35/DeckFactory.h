/* DeckFactory.h - abstract factory template for a deck of Card or Rubis.
   Template: the method definitions go in this header, so there is no .cpp.
   The deck owns its cards/rubis and deletes them when it is destroyed. */

#ifndef DECKFACTORY_H
#define DECKFACTORY_H

#include <algorithm>
#include <cstddef>
#include <vector>

template <class C>
class DeckFactory {
public:
    /* Deletes every card/rubis the deck created. */
    virtual ~DeckFactory() {
        for (C* item : items) {
            delete item;
        }
    }

    /* Shuffles the cards still in the deck (must compile as C++14 for std::random_shuffle). */
    void shuffle() {
        std::random_shuffle(items.begin() + next, items.end());
    }

    /* Returns the next card/rubis, or nullptr if the deck is empty. */
    C* getNext() {
        return isEmpty() ? nullptr : items[next++];
    }

    /* Returns true if there are no more cards/rubis to deal. */
    bool isEmpty() const {
        return next >= items.size();
    }

protected:
    DeckFactory() = default; // protected: only CardDeck/RubisDeck can build a deck
    std::vector<C*> items;   // the cards or rubis in the deck
    std::size_t next = 0;    // index of the next item getNext() returns
};

#endif
