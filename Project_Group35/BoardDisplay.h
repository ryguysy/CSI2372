/* BoardDisplay.h - how the board is printed.
   BoardDisplay prints the full 5x5 grid (base game).
   ExpertBoardDisplay prints only the face-up cards in a row (expert display mode). */

#ifndef BOARDDISPLAY_H
#define BOARDDISPLAY_H

#include <iostream>

class Board;

class BoardDisplay {
public:
    virtual ~BoardDisplay() = default;
    /* Prints the board to the stream. */
    virtual void print(std::ostream&, const Board&) const;
};

class ExpertBoardDisplay : public BoardDisplay {
public:
    /* Prints the face-up cards side by side with their positions underneath. */
    void print(std::ostream&, const Board&) const override;
};

#endif
