/* RubisDeck.h - the single deck of 7 rubis rewards */

#ifndef RUBISDECK_H
#define RUBISDECK_H

#include "DeckFactory.h"
#include "Rubis.h"

class RubisDeck : public DeckFactory<Rubis> {
public:
    static RubisDeck& make_RubisDeck();
private:
    RubisDeck();
    RubisDeck(const RubisDeck&) = delete;            // no copies: there is only one deck
    RubisDeck& operator=(const RubisDeck&) = delete;
};

#endif
