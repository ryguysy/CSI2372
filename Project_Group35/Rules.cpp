/* Rules.cpp - implementation of Rules (base game) */

#include "Rules.h"

#include <stdexcept>

/* Returns true if the current card of the Game has the same animal or background
   as the previous card. The first card of a round always matches. */
bool Rules::isValid(const Game& game) const {
    const Card* previous = game.getPreviousCard();
    const Card* current = game.getCurrentCard();
    if (previous == nullptr || current == nullptr) {
        return true;
    }
    return FaceAnimal(*previous) == FaceAnimal(*current)
        || FaceBackground(*previous) == FaceBackground(*current);
}

// Returns true once 7 rounds of the Game have been played.
bool Rules::gameOver(const Game& game) const {
    return game.getRound() >= 7;
}

// Returns true if only one player of the Game is still active.
bool Rules::roundOver(const Game& game) const {
    const std::vector<Player>& players = game.getPlayers();
    int active = 0;
    for (std::size_t i = 0; i < players.size(); ++i) {
        if (players[i].isActive()) {
            ++active;
        }
    }
    return active <= 1;
}

/* Returns the next active Player, going around the table in order.
   Throws std::logic_error if no player is active. */
const Player& Rules::getNextPlayer(const Game& game) {
    const std::vector<Player>& players = game.getPlayers();
    for (std::size_t tries = 0; tries < players.size(); ++tries) {
        const Player& player = players[turn % players.size()];
        turn = (turn + 1) % players.size();
        if (player.isActive()) {
            return player;
        }
    }
    throw std::logic_error("No active player");
}

// Called at the start of each round. Nothing to reset in the base game.
void Rules::startRound() {}

// Returns true if the current player may not pick the Position. Never in the base game.
bool Rules::isBlocked(const Position&) const {
    return false;
}

// Uses the power of the card just turned over. Cards have no powers in the base game, so returns false.
bool Rules::applyPower(Game&, const Position&) {
    return false;
}
