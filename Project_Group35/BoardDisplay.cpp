/* BoardDisplay.cpp - implementation of the board display modes */

#include "BoardDisplay.h"

#include <string>
#include "Board.h"
#include "Input.h"

namespace {

const std::string MARGIN = "    "; // space for the row letter on the left

}

/* Prints the full grid with row letters on the left and column numbers below.
   os: std::ostream& - the stream to print to
   board: const Board& - the board to print */
void BoardDisplay::print(std::ostream& os, const Board& board) const {
    for (int row = 0; row < Board::DISPLAY_ROWS; ++row) {
        const bool middleOfCard = row % 4 == 1;
        const std::string label = middleOfCard ? std::string(1, static_cast<char>('A' + row / 4)) + "   " : MARGIN;
        os << label << board.getDisplayRow(row) << '\n';
    }
    os << '\n' << MARGIN << " 1   2   3   4   5\n";
}

/* Prints only the face-up cards, side by side, with their positions underneath.
   os: std::ostream& - the stream to print to
   board: const Board& - the board to print */
void ExpertBoardDisplay::print(std::ostream& os, const Board& board) const {
    const std::vector<Position>& positions = board.getFaceUpPositions();
    for (int row = 0; row < 3; ++row) {
        for (const Position& pos : positions) {
            os << (*board.getCard(pos.letter, pos.number))(row) << ' ';
        }
        os << '\n';
    }
    for (const Position& pos : positions) {
        os << toString(pos) << "  ";
    }
    os << '\n';
}
