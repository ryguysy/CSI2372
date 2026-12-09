/* RubisDeck.cpp - implementation of RubisDeck */

#include "RubisDeck.h"

/* Creates the 7 rubis: three 1s, two 2s, one 3 and one 4.
   Private: use make_RubisDeck() instead. */
RubisDeck::RubisDeck() {
    const int values[] = { 1, 1, 1, 2, 2, 3, 4 };
    for (int value : values) {
        items.push_back(new Rubis(value));
    }
}

/* Returns: RubisDeck& - the one and only RubisDeck (created on the first call). */
RubisDeck& RubisDeck::make_RubisDeck() {
    static RubisDeck deck;
    return deck;
}
