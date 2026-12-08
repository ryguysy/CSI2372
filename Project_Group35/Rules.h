/* Rules.h - checks selections, the end of a round or game, and whose turn is next.
   The extra virtual methods are hooks that do nothing in the base game;
   ExpertRules overrides them to add the animal powers. */

#ifndef RULES_H
#define RULES_H

#include <cstddef>
#include "Game.h"
#include "Player.h"

class Rules {
public:
    virtual ~Rules() = default;
    bool isValid(const Game&) const;
    bool gameOver(const Game&) const;
    bool roundOver(const Game&) const;
    virtual const Player& getNextPlayer(const Game&);

    /* Called at the start of every round. */
    virtual void startRound();

    /* Returns true if the position may not be chosen this turn. */
    virtual bool isBlocked(const Position&) const;

    /* Called after a valid card is turned up at the position.
       Returns true if the same player must turn over another card. */
    virtual bool applyPower(Game&, const Position&);

protected:
    std::size_t turn = 0; // index into Game::getPlayers() of the next player
};

#endif
