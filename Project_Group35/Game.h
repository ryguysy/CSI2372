/* Game.h - the current state of the game */

#ifndef GAME_H
#define GAME_H

#include <iostream>
#include "Board.h"
#include "Player.h"

class Game {
public:
    int getRound();
    void addPlayer(const Player&);
    Player& getPlayer(Side);
    const Card* getPreviousCard();
    const Card* getCurrentCard();
    void setCurrentCard(const Card*);
    Card* getCard(const Letter&, const Number&);
    void setCard(const Letter&, const Number&, Card*);
private:
    Board board;
};

std::ostream& operator<<(std::ostream&, const Game&);

#endif
