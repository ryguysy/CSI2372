/* Game.cpp - implementation of Game */

#include "Game.h"

#include <algorithm>
#include <stdexcept>

/* Returns the current round (0-6; 7 means the game is over). */
int Game::getRound() const {
    return round;
}

/* Sets the current round. */
void Game::setRound(int newRound) {
    round = newRound;
}

/* Adds a player to the game. */
void Game::addPlayer(const Player& player) {
    players.push_back(player);
}

/* Returns the player sitting on the given side. Throws std::out_of_range if there is none. */
Player& Game::getPlayer(Side side) {
    auto found = std::find_if(players.begin(), players.end(),
        [side](const Player& p) { return p.getSide() == side; });
    if (found == players.end()) {
        throw std::out_of_range("No player on that side");
    }
    return *found;
}

/* Read-only version of getPlayer. */
const Player& Game::getPlayer(Side side) const {
    return const_cast<Game*>(this)->getPlayer(side);
}

/* Returns all players in turn order. */
const std::vector<Player>& Game::getPlayers() const {
    return players;
}

/* Returns the card turned up before the current one (nullptr if none). */
const Card* Game::getPreviousCard() const {
    return previousCard;
}

/* Returns the card turned up last (nullptr if none). */
const Card* Game::getCurrentCard() const {
    return currentCard;
}

/* The current card becomes the previous card and the new card becomes the current card. */
void Game::setCurrentCard(const Card* card) {
    previousCard = currentCard;
    currentCard = card;
}

/* Returns the card at the position on the board. */
Card* Game::getCard(const Letter& letter, const Number& number) {
    return board.getCard(letter, number);
}

/* Puts a card at the position on the board. */
void Game::setCard(const Letter& letter, const Number& number, Card* card) {
    board.setCard(letter, number, card);
}

/* Returns the board. */
Board& Game::getBoard() {
    return board;
}

/* Returns the board (read only). */
const Board& Game::getBoard() const {
    return board;
}

/* Prints the round, the board and all players. */
std::ostream& operator<<(std::ostream& os, const Game& game) {
    os << "\n===== Round " << game.getRound() + 1 << " of 7 =====\n\n";
    os << game.getBoard() << '\n';
    for (const Player& player : game.getPlayers()) {
        os << player << '\n';
    }
    return os;
}
