/* Player.h - a player: name, side of the board, active status and rubies won */

#ifndef PLAYER_H
#define PLAYER_H

#include <iostream>
#include <string>
#include "Rubis.h"

enum class Side { top, bottom, left, right };

class Player {
public:
    Player(const std::string& name, Side side);
    std::string getName() const;
    void setActive(bool);
    bool isActive() const;
    int getNRubies() const;
    void addRubis(const Rubis&);
    void setDisplayMode(bool endOfGame);
    bool getDisplayMode() const; // true once the game is over
    Side getSide() const;
    void setSide(Side);
private:
    std::string name;
    Side side;
    bool active = true;
    int nRubies = 0;
    bool endOfGame = false;
};

std::ostream& operator<<(std::ostream&, const Player&);

#endif
