/* Rules.h - checks selections, the end of a round or game, and whose turn is next */

#ifndef RULES_H
#define RULES_H

#include <cstddef>
#include "Game.h"
#include "Player.h"

class Rules {
public:
    virtual ~Rules() = default; // virtual so expert rules can derive from Rules
    bool isValid(const Game&) const;
    bool gameOver(const Game&) const;
    bool roundOver(const Game&) const;
    const Player& getNextPlayer(const Game&);
private:
    std::size_t turn = 0; // index into Game::getPlayers() of the next player
};

#endif
