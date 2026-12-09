/* Player.cpp - implementation of Player */

#include "Player.h"

namespace {

// Side names, in the same order as the Side enumeration.
const char* const sideNames[] = { "top", "bottom", "left", "right" };

}

// Creates an active player with no rubies, given a name (std::string) and a Side.
Player::Player(const std::string& name, Side side) : name(name), side(side) {}

// Returns the player's name (std::string).
std::string Player::getName() const {
    return name;
}

// Sets whether the player is still in the current round (bool).
void Player::setActive(bool isActive) {
    active = isActive;
}

// Returns true if the player is still in the current round.
bool Player::isActive() const {
    return active;
}

// Returns the number of rubies won so far (int).
int Player::getNRubies() const {
    return nRubies;
}

// Adds the value of a Rubis to the player's total.
void Player::addRubis(const Rubis& rubis) {
    nRubies += rubis;
}

// true: print the ruby count (end of game); false: print the side and status.
void Player::setDisplayMode(bool endOfGame) {
    this->endOfGame = endOfGame;
}

// Returns the display mode (bool, true at the end of the game).
bool Player::getDisplayMode() const {
    return endOfGame;
}

// Returns the Side of the board the player sits on.
Side Player::getSide() const {
    return side;
}

// Moves the player to another Side of the board.
void Player::setSide(Side newSide) {
    side = newSide;
}

/* Prints the player to os and returns os:
   "Name: left (active)" during the game, "Name: 3 rubies" at the end. */
std::ostream& operator<<(std::ostream& os, const Player& player) {
    os << player.getName() << ": ";
    if (player.getDisplayMode()) {
        return os << rubiesText(player.getNRubies());
    }
    return os << sideNames[static_cast<int>(player.getSide())]
              << (player.isActive() ? " (active)" : " (inactive)");
}
