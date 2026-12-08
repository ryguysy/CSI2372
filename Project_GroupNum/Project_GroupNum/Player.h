/* Player.h - a player: name, side of the board, active status and rubies won */

#ifndef PLAYER_H
#define PLAYER_H

#include <iostream>
#include <string>
#include "Rubis.h"

enum class Side { top, bottom, left, right };

class Player {
public:
    std::string getName() const;
    void setActive(bool);
    bool isActive();
    int getNRubies() const;
    void addRubis(const Rubis&);
    void setDisplayMode(bool endOfGame);
    Side getSide();
    void setSide(Side);
};

std::ostream& operator<<(std::ostream&, const Player&);

#endif
