/* Player.cpp - implementation of Player */

#include "Player.h"

namespace {

// Side names, in the same order as the Side enumeration.
const char* const sideNames[] = { "top", "bottom", "left", "right" };

}

/* Creates an active player with no rubies. */
Player::Player(const std::string& name, Side side) : name(name), side(side) {}

/* Returns the player's name. */
std::string Player::getName() const {
    return name;
}

/* Sets whether the player is still in the current round. */
void Player::setActive(bool isActive) {
    active = isActive;
}

/* Returns true if the player is still in the current round. */
bool Player::isActive() const {
    return active;
}

/* Returns the number of rubies won so far. */
int Player::getNRubies() const {
    return nRubies;
}

/* Adds the value of a rubis card to the player's total. */
void Player::addRubis(const Rubis& rubis) {
    nRubies += rubis;
}

/* true: print the ruby count (end of game). false: print side and status. */
void Player::setDisplayMode(bool endOfGame) {
    this->endOfGame = endOfGame;
}

/* Returns the current display mode. */
bool Player::getDisplayMode() const {
    return endOfGame;
}

/* Returns the side of the board the player sits on. */
Side Player::getSide() const {
    return side;
}

/* Changes the side of the board the player sits on. */
void Player::setSide(Side newSide) {
    side = newSide;
}

/* Prints "Name: left (active)" during the game, or "Name: 3 rubies" at the end. */
std::ostream& operator<<(std::ostream& os, const Player& player) {
    os << player.getName() << ": ";
    if (player.getDisplayMode()) {
        return os << player.getNRubies() << " rubies";
    }
    return os << sideNames[static_cast<int>(player.getSide())]
              << (player.isActive() ? " (active)" : " (inactive)");
}
