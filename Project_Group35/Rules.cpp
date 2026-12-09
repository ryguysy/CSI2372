/* Rules.cpp - implementation of Rules (base game) */

#include "Rules.h"

#include <stdexcept>

/* Checks the card just turned over. The first card of a round always matches.
   game: const Game& - the game, used for its previous and current card
   Returns: bool - true if the current card has the same animal or background as the previous card */
bool Rules::isValid(const Game& game) const {
    const Card* previous = game.getPreviousCard();
    const Card* current = game.getCurrentCard();
    if (previous == nullptr || current == nullptr) {
        return true;
    }
    return FaceAnimal(*previous) == FaceAnimal(*current)
        || FaceBackground(*previous) == FaceBackground(*current);
}

/* game: const Game& - the game
   Returns: bool - true once 7 rounds have been played */
bool Rules::gameOver(const Game& game) const {
    return game.getRound() >= 7;
}

/* game: const Game& - the game
   Returns: bool - true if only one player is still active */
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

/* Finds whose turn it is, going around the table in order and skipping inactive players.
   game: const Game& - the game, used for its players
   Returns: const Player& - the next active player
   Throws: std::logic_error if no player is active */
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

/* Called at the start of every round. Base game: nothing to reset. */
void Rules::startRound() {}

/* pos: const Position& - a card position
   Returns: bool - true if the current player may not choose it. Base game: always false. */
bool Rules::isBlocked(const Position&) const {
    return false;
}

/* Uses the power of the card just turned over. Base game: cards have no powers.
   game: Game& - the game
   pos: const Position& - where the card was turned over
   Returns: bool - true if the player must turn over another card (always false here) */
bool Rules::applyPower(Game&, const Position&) {
    return false;
}
