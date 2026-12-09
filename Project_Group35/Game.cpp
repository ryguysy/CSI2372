/* Game.cpp - implementation of Game */

#include "Game.h"

#include <algorithm>
#include <stdexcept>

namespace {

/* Finds the player on a side. Works for both const and non-const player lists.
   players: the list of players to search
   side: Side - the side to look for
   Returns: a reference to the player on that side
   Throws: std::out_of_range if nobody sits on that side */
template <class Players>
auto& findPlayer(Players& players, Side side) {
    auto found = std::find_if(players.begin(), players.end(),
        [side](const Player& p) { return p.getSide() == side; });
    if (found == players.end()) {
        throw std::out_of_range("No player on that side");
    }
    return *found;
}

}

/* Returns: int - the current round (0-6; 7 means the game is over). */
int Game::getRound() const {
    return round;
}

/* Sets the current round.
   newRound: int - the new round number */
void Game::setRound(int newRound) {
    round = newRound;
}

/* Adds a player to the game.
   player: const Player& - the player to add (a copy is stored) */
void Game::addPlayer(const Player& player) {
    players.push_back(player);
}

/* side: Side - the side of the board
   Returns: Player& - the player sitting on that side
   Throws: std::out_of_range if nobody sits on that side */
Player& Game::getPlayer(Side side) {
    return findPlayer(players, side);
}

/* Read-only version of getPlayer.
   side: Side - the side of the board
   Returns: const Player& - the player sitting on that side
   Throws: std::out_of_range if nobody sits on that side */
const Player& Game::getPlayer(Side side) const {
    return findPlayer(players, side);
}

/* Returns: const std::vector<Player>& - all players in turn order. */
const std::vector<Player>& Game::getPlayers() const {
    return players;
}

/* Returns: const Card* - the card turned up before the current one (nullptr if none). */
const Card* Game::getPreviousCard() const {
    return previousCard;
}

/* Returns: const Card* - the card turned up last (nullptr if none). */
const Card* Game::getCurrentCard() const {
    return currentCard;
}

/* The current card becomes the previous card and the new card becomes the current card.
   card: const Card* - the card just turned up */
void Game::setCurrentCard(const Card* card) {
    previousCard = currentCard;
    currentCard = card;
}

/* Clears the previous and current card (used at the start of a round). */
void Game::resetCards() {
    previousCard = nullptr;
    currentCard = nullptr;
}

/* Calls Board::getCard.
   letter, number: const Letter&, const Number& - the position of the card
   Returns: Card* - the card at that position
   Throws: OutOfRange for an invalid position */
Card* Game::getCard(const Letter& letter, const Number& number) {
    return board.getCard(letter, number);
}

/* Calls Board::setCard.
   letter, number: const Letter&, const Number& - the position
   card: Card* - the card to put there
   Throws: OutOfRange for an invalid position */
void Game::setCard(const Letter& letter, const Number& number, Card* card) {
    board.setCard(letter, number, card);
}

/* Returns: Board& - the board. */
Board& Game::getBoard() {
    return board;
}

/* Returns: const Board& - the board (read only). */
const Board& Game::getBoard() const {
    return board;
}

/* Prints the round, the board and all players.
   os: std::ostream& - the stream to print to
   game: const Game& - the game to print
   Returns: std::ostream& - the same stream */
std::ostream& operator<<(std::ostream& os, const Game& game) {
    os << "\n===== Round " << game.getRound() + 1 << " of 7 =====\n\n";
    os << game.getBoard() << '\n';
    for (const Player& player : game.getPlayers()) {
        os << player << '\n';
    }
    return os;
}
