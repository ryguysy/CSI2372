/* DeckFactory.h - abstract factory template for a deck of Card or Rubis.
   Template: the method definitions go in this header, so there is no .cpp */

#ifndef DECKFACTORY_H
#define DECKFACTORY_H

#include <algorithm>
#include <cstddef>
#include <vector>

template <class C>
class DeckFactory {
public:
    virtual ~DeckFactory() = default;
    void shuffle(); // must use std::random_shuffle: compile as C++14
    C* getNext();
    bool isEmpty() const;
protected:
    DeckFactory() = default; // protected: only CardDeck/RubisDeck can build a deck
    std::vector<C*> items;   // the cards or rubis in the deck
    std::size_t next = 0;    // index of the next item getNext() returns
};

#endif
