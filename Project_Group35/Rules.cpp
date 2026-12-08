/* Rules.cpp - implementation of Rules (base game) */

#include "Rules.h"

#include <algorithm>
#include <stdexcept>

/* Returns true if the current card matches the previous card's animal or background.
   The first card of a round always matches. */
bool Rules::isValid(const Game& game) const {
    const Card* previous = game.getPreviousCard();
    const Card* current = game.getCurrentCard();
    if (previous == nullptr || current == nullptr) {
        return true;
    }
    return FaceAnimal(*previous) == FaceAnimal(*current)
        || FaceBackground(*previous) == FaceBackground(*current);
}

/* Returns true once 7 rounds have been played. */
bool Rules::gameOver(const Game& game) const {
    return game.getRound() >= 7;
}

/* Returns true if only one player is still active. */
bool Rules::roundOver(const Game& game) const {
    const std::vector<Player>& players = game.getPlayers();
    return std::count_if(players.begin(), players.end(),
        [](const Player& p) { return p.isActive(); }) <= 1;
}

/* Returns the next active player, going around the table in order. */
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

/* Base game: nothing to reset. */
void Rules::startRound() {}

/* Base game: no card is ever blocked. */
bool Rules::isBlocked(const Position&) const {
    return false;
}

/* Base game: cards have no powers. */
bool Rules::applyPower(Game&, const Position&) {
    return false;
}
