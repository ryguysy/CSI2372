/* Player.cpp - implementation of Player */

#include "Player.h"

namespace {

// Side names, in the same order as the Side enumeration.
const char* const sideNames[] = { "top", "bottom", "left", "right" };

}

/* Creates an active player with no rubies.
   name: const std::string& - the player's name
   side: Side - the side of the board the player sits on */
Player::Player(const std::string& name, Side side) : name(name), side(side) {}

/* Returns: std::string - the player's name. */
std::string Player::getName() const {
    return name;
}

/* Sets whether the player is still in the current round.
   isActive: bool - true if the player is still in the round */
void Player::setActive(bool isActive) {
    active = isActive;
}

/* Returns: bool - true if the player is still in the current round. */
bool Player::isActive() const {
    return active;
}

/* Returns: int - the number of rubies won so far. */
int Player::getNRubies() const {
    return nRubies;
}

/* Adds the value of a rubis to the player's total.
   rubis: const Rubis& - the rubis won */
void Player::addRubis(const Rubis& rubis) {
    nRubies += rubis;
}

/* Chooses what is printed for the player.
   endOfGame: bool - true prints the ruby count, false prints side and status */
void Player::setDisplayMode(bool endOfGame) {
    this->endOfGame = endOfGame;
}

/* Returns: bool - true if the ruby count is printed (end of game). */
bool Player::getDisplayMode() const {
    return endOfGame;
}

/* Returns: Side - the side of the board the player sits on. */
Side Player::getSide() const {
    return side;
}

/* Changes the side of the board the player sits on.
   newSide: Side - the new side */
void Player::setSide(Side newSide) {
    side = newSide;
}

/* Prints "Name: left (active)" during the game, or "Name: 3 rubies" at the end.
   os: std::ostream& - the stream to print to
   player: const Player& - the player to print
   Returns: std::ostream& - the same stream */
std::ostream& operator<<(std::ostream& os, const Player& player) {
    os << player.getName() << ": ";
    if (player.getDisplayMode()) {
        return os << rubiesText(player.getNRubies());
    }
    return os << sideNames[static_cast<int>(player.getSide())]
              << (player.isActive() ? " (active)" : " (inactive)");
}
