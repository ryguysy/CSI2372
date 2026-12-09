/* Board.h - the 5x5 board of cards (empty centre) and its screen display */

#ifndef BOARD_H
#define BOARD_H

#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include "Card.h"

enum Letter { A, B, C, D, E };
enum Number { One, Two, Three, Four, Five };

class OutOfRange {};  // thrown for an invalid Letter/Number combination
class NoMoreCards {}; // thrown by Board() if the deck runs out

/* A position on the board, e.g. {B, Four} is "B4". */
struct Position {
    Letter letter;
    Number number;
};

class BoardDisplay; // decides how the board is printed (see BoardDisplay.h)

class Board {
public:
    static const int SIZE = 5;          // 5x5 grid
    static const int NUM_CARDS = 24;    // every position except the centre
    static const int DISPLAY_ROWS = 19;  // 5 cards x 3 rows + 4 blank rows
    static const int DISPLAY_WIDTH = 19; // 5 cards x 3 characters + 4 spaces

    Board();
    bool isFaceUp(const Letter&, const Number&) const;
    bool turnFaceUp(const Letter&, const Number&);
    bool turnFaceDown(const Letter&, const Number&);
    Card* getCard(const Letter&, const Number&);
    const Card* getCard(const Letter&, const Number&) const; // const version for printing
    void setCard(const Letter&, const Number&, Card*);
    void allFacesDown();
    const std::string& getDisplayRow(int row) const; // one of the 19 display rows

    const std::vector<Position>& getFaceUpPositions() const; // face-up cards, in the order turned up
    const BoardDisplay& getDisplay() const;
    void setDisplay(std::shared_ptr<const BoardDisplay>);    // choose normal or expert display

    static bool isValidPosition(int row, int col);       // false outside the grid or at the centre
    static const std::vector<Position>& allPositions();  // the 24 card positions

private:
    Card* cards[SIZE][SIZE] = {};      // nullptr at the empty centre C3
    bool faceUp[SIZE][SIZE] = {};
    std::string display[DISPLAY_ROWS]; // the screen display ("array of strings")
    std::vector<Position> faceUpOrder;
    std::shared_ptr<const BoardDisplay> displayMode;

    static void checkRange(const Letter&, const Number&); // throws OutOfRange
    void updateDisplay(const Letter&, const Number&);     // redraws one card in display
};

std::ostream& operator<<(std::ostream&, const Board&);

#endif
