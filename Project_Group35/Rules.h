/* Rules.h - checks selections, the end of a round or game, and whose turn is next */

#ifndef RULES_H
#define RULES_H

#include "Game.h"
#include "Player.h"

class Rules {
public:
    bool isValid(const Game&);
    bool gameOver(const Game&);
    bool roundOver(const Game&);
    const Player& getNextPlayer(const Game&);
};

#endif
