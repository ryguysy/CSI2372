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
};

#endif
