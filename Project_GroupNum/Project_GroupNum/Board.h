/* Board.h - the 5x5 board of cards (empty centre) and its screen display */

#ifndef BOARD_H
#define BOARD_H

#include <iostream>
#include "Card.h"

enum Letter { A, B, C, D, E };
enum Number { One, Two, Three, Four, Five };

class OutOfRange {};  // thrown for an invalid Letter/Number combination
class NoMoreCards {}; // thrown by Board() if the deck runs out

class Board {
public:
    Board();
    bool isFaceUp(const Letter&, const Number&) const;
    bool turnFaceUp(const Letter&, const Number&);
    bool turnFaceDown(const Letter&, const Number&);
    Card* getCard(const Letter&, const Number&);
    void setCard(const Letter&, const Number&, Card*);
    void allFacesDown();
};

std::ostream& operator<<(std::ostream&, const Board&);

#endif
