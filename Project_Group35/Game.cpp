/* Game.cpp - implementation of Game */

#include "Game.h"

#include <stdexcept>

// Returns the current round (int, 0-6; 7 once the game is over).
int Game::getRound() const {
    return round;
}

// Sets the current round (int).
void Game::setRound(int newRound) {
    round = newRound;
}

// Adds a copy of a Player to the game.
void Game::addPlayer(const Player& player) {
    players.push_back(player);
}

// Returns the Player sitting on a Side. Throws std::out_of_range if nobody is there.
Player& Game::getPlayer(Side side) {
    for (std::size_t i = 0; i < players.size(); ++i) {
        if (players[i].getSide() == side) {
            return players[i];
        }
    }
    throw std::out_of_range("No player on that side");
}

// Read-only version of getPlayer.
const Player& Game::getPlayer(Side side) const {
    for (std::size_t i = 0; i < players.size(); ++i) {
        if (players[i].getSide() == side) {
            return players[i];
        }
    }
    throw std::out_of_range("No player on that side");
}

// Returns all players in turn order (std::vector<Player>).
const std::vector<Player>& Game::getPlayers() const {
    return players;
}

// Returns the card turned up before the current one (const Card*, nullptr if none).
const Card* Game::getPreviousCard() const {
    return previousCard;
}

// Returns the card turned up last (const Card*, nullptr if none).
const Card* Game::getCurrentCard() const {
    return currentCard;
}

// Makes the current card the previous one and card (const Card*) the new current card.
void Game::setCurrentCard(const Card* card) {
    previousCard = currentCard;
    currentCard = card;
}

// Clears the previous and current card at the start of a round.
void Game::resetCards() {
    previousCard = nullptr;
    currentCard = nullptr;
}

// Returns the Card* at a position on the board. Throws OutOfRange for an invalid position.
Card* Game::getCard(const Letter& letter, const Number& number) {
    return board.getCard(letter, number);
}

// Puts a Card* at a position on the board. Throws OutOfRange for an invalid position.
void Game::setCard(const Letter& letter, const Number& number, Card* card) {
    board.setCard(letter, number, card);
}

// Returns the Board.
Board& Game::getBoard() {
    return board;
}

// Returns the Board (read only).
const Board& Game::getBoard() const {
    return board;
}

// Prints the round, the board and all players to os, and returns os.
std::ostream& operator<<(std::ostream& os, const Game& game) {
    os << "\n===== Round " << game.getRound() + 1 << " of 7 =====\n\n";
    os << game.getBoard() << '\n';
    for (const Player& player : game.getPlayers()) {
        os << player << '\n';
    }
    return os;
}
