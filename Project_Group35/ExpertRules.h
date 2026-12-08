/* ExpertRules.h - the expert rules mode: each animal has a power.
     Octopus - swaps places with an adjacent card (same row or column).
     Penguin - the player may turn a face-up card face down (not if it is the first card).
     Walrus  - the player blocks a face-down card for the next player.
     Crab    - the player must turn over another card right away.
     Turtle  - the next player is skipped. */

#ifndef EXPERTRULES_H
#define EXPERTRULES_H

#include <map>
#include <memory>
#include "Rules.h"

class ExpertRules;

/* One animal's power. Each animal has its own subclass. */
class CardPower {
public:
    virtual ~CardPower() = default;
    /* Uses the power of the card at the position.
       Returns true if the player must turn over another card. */
    virtual bool apply(Game&, ExpertRules&, const Position&) const = 0;
};

class ExpertRules : public Rules {
public:
    ExpertRules();

    const Player& getNextPlayer(const Game&) override;
    void startRound() override;
    bool isBlocked(const Position&) const override;
    bool applyPower(Game&, const Position&) override;

    /* Blocks a position for the next player (walrus). */
    void blockForNextPlayer(const Position&);

    /* Makes the next player lose their turn (turtle). */
    void skipNextPlayer();

private:
    std::map<FaceAnimal, std::unique_ptr<CardPower>> powers;
    bool hasPendingBlock = false; // set by the walrus, used by the next player
    Position pendingBlock{};
    bool hasBlock = false;        // the block that applies to the current player
    Position block{};
    bool skipNext = false;        // set by the turtle
};

#endif
