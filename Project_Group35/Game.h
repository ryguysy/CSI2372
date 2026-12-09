/* Game.h - the current state of the game */

#ifndef GAME_H
#define GAME_H

#include <iostream>
#include <vector>
#include "Board.h"
#include "Player.h"

class Game {
public:
    int getRound() const;
    void setRound(int);
    void addPlayer(const Player&);
    Player& getPlayer(Side);
    const Player& getPlayer(Side) const;
    const std::vector<Player>& getPlayers() const;
    const Card* getPreviousCard() const;
    const Card* getCurrentCard() const;
    void setCurrentCard(const Card*);
    void resetCards(); // clears the previous and current card
    Card* getCard(const Letter&, const Number&);
    void setCard(const Letter&, const Number&, Card*);
    Board& getBoard();
    const Board& getBoard() const;
private:
    Board board;
    std::vector<Player> players;
    int round = 0;
    const Card* previousCard = nullptr;
    const Card* currentCard = nullptr;
};

std::ostream& operator<<(std::ostream&, const Game&);

#endif
