/* DeckFactory.h - abstract factory template for a deck of Card or Rubis.
   Template: the method definitions go in this header, so there is no .cpp */

#ifndef DECKFACTORY_H
#define DECKFACTORY_H

template <class C>
class DeckFactory {
public:
    void shuffle(); // must use std::random_shuffle: compile as C++14
    C* getNext();
    bool isEmpty() const;
};

#endif
