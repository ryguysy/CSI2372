/* Board.h - the 5x5 board of cards (empty centre) and its screen display */

#ifndef BOARD_H
#define BOARD_H

#include <iostream>
#include <string>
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
    const Card* getCard(const Letter&, const Number&) const; // const version for printing
    void setCard(const Letter&, const Number&, Card*);
    void allFacesDown();
    const std::string& getDisplayRow(int row) const; // one of the 19 display rows
private:
    static const int SIZE = 5;          // 5x5 grid
    static const int DISPLAY_ROWS = 19; // 5 cards x 3 rows + 4 blank rows

    Card* cards[SIZE][SIZE] = {};      // nullptr at the empty centre C3
    bool faceUp[SIZE][SIZE] = {};
    std::string display[DISPLAY_ROWS]; // the screen display ("array of strings")

    static void checkRange(const Letter&, const Number&); // throws OutOfRange
    void updateDisplay(const Letter&, const Number&);     // redraws one card in display
};

std::ostream& operator<<(std::ostream&, const Board&);

#endif
