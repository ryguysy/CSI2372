/* Board.cpp - implementation of Board */

#include "Board.h"

#include "BoardDisplay.h"
#include "CardDeck.h"

namespace {

const int CARD_WIDTH = 3;     // a card is 3x3 characters
const int CARD_SPACING = 4;   // card width plus one space
const std::string FACE_DOWN = "zzz";

// The display used unless the expert display is chosen.
BoardDisplay normalDisplay;

}

/* Creates the board: fills every position except the centre with a card
   from the shuffled CardDeck. All cards start face down.
   Throws: NoMoreCards if the deck runs out of cards */
Board::Board() : displayMode(&normalDisplay) {
    for (std::string& row : display) {
        row = std::string(DISPLAY_WIDTH, ' ');
    }
    CardDeck& deck = CardDeck::make_CardDeck();
    deck.shuffle();
    for (const Position& pos : allPositions()) {
        Card* card = deck.getNext();
        if (card == nullptr) {
            throw NoMoreCards();
        }
        setCard(pos.letter, pos.number, card);
    }
}

/* Checks whether a row/column is a card position.
   row: int - the row (0 = A ... 4 = E)
   col: int - the column (0 = 1 ... 4 = 5)
   Returns: bool - false if outside the grid or at the empty centre C3 */
bool Board::isValidPosition(int row, int col) {
    const int centre = SIZE / 2;
    const bool inGrid = row >= 0 && row < SIZE && col >= 0 && col < SIZE;
    return inGrid && !(row == centre && col == centre);
}

/* Returns: const std::vector<Position>& - the 24 card positions, row by row (A1, A2, ..., E5). */
const std::vector<Position>& Board::allPositions() {
    static std::vector<Position> positions;
    if (positions.empty()) {
        for (int row = 0; row < SIZE; ++row) {
            for (int col = 0; col < SIZE; ++col) {
                if (isValidPosition(row, col)) {
                    positions.push_back({ static_cast<Letter>(row), static_cast<Number>(col) });
                }
            }
        }
    }
    return positions;
}

/* Checks a position.
   letter, number: const Letter&, const Number& - the position to check
   Throws: OutOfRange if it is not a card position */
void Board::checkRange(const Letter& letter, const Number& number) {
    if (!isValidPosition(letter, number)) {
        throw OutOfRange();
    }
}

/* letter, number: const Letter&, const Number& - the position of the card
   Returns: bool - true if the card is face up
   Throws: OutOfRange for an invalid position */
bool Board::isFaceUp(const Letter& letter, const Number& number) const {
    checkRange(letter, number);
    return faceUp[letter][number];
}

/* Turns a card face up.
   letter, number: const Letter&, const Number& - the position of the card
   Returns: bool - false if the card was already face up
   Throws: OutOfRange for an invalid position */
bool Board::turnFaceUp(const Letter& letter, const Number& number) {
    if (isFaceUp(letter, number)) {
        return false;
    }
    faceUp[letter][number] = true;
    faceUpOrder.push_back({ letter, number });
    updateDisplay(letter, number);
    return true;
}

/* Turns a card face down.
   letter, number: const Letter&, const Number& - the position of the card
   Returns: bool - false if the card was already face down
   Throws: OutOfRange for an invalid position */
bool Board::turnFaceDown(const Letter& letter, const Number& number) {
    if (!isFaceUp(letter, number)) {
        return false;
    }
    faceUp[letter][number] = false;
    for (std::size_t i = 0; i < faceUpOrder.size(); ++i) {
        if (faceUpOrder[i].letter == letter && faceUpOrder[i].number == number) {
            faceUpOrder.erase(faceUpOrder.begin() + i);
            break;
        }
    }
    updateDisplay(letter, number);
    return true;
}

/* letter, number: const Letter&, const Number& - the position of the card
   Returns: Card* - the card at that position
   Throws: OutOfRange for an invalid position */
Card* Board::getCard(const Letter& letter, const Number& number) {
    checkRange(letter, number);
    return cards[letter][number];
}

/* Read-only version of getCard.
   letter, number: const Letter&, const Number& - the position of the card
   Returns: const Card* - the card at that position
   Throws: OutOfRange for an invalid position */
const Card* Board::getCard(const Letter& letter, const Number& number) const {
    checkRange(letter, number);
    return cards[letter][number];
}

/* Puts a card at a position (its face-up/face-down state does not change).
   letter, number: const Letter&, const Number& - the position
   card: Card* - the card to put there
   Throws: OutOfRange for an invalid position */
void Board::setCard(const Letter& letter, const Number& number, Card* card) {
    checkRange(letter, number);
    cards[letter][number] = card;
    updateDisplay(letter, number);
}

/* Turns every card face down. */
void Board::allFacesDown() {
    for (const Position& pos : allPositions()) {
        turnFaceDown(pos.letter, pos.number);
    }
}

/* row: int - the display row (0-18)
   Returns: const std::string& - that row of the screen display */
const std::string& Board::getDisplayRow(int row) const {
    return display[row];
}

/* Returns: const std::vector<Position>& - the face-up positions in the order they were turned up. */
const std::vector<Position>& Board::getFaceUpPositions() const {
    return faceUpOrder;
}

/* Returns: const BoardDisplay& - the object that prints this board. */
const BoardDisplay& Board::getDisplay() const {
    return *displayMode;
}

/* Changes how the board is printed.
   newDisplay: const BoardDisplay* - a BoardDisplay or ExpertBoardDisplay that outlives the board */
void Board::setDisplay(const BoardDisplay* newDisplay) {
    displayMode = newDisplay;
}

/* Redraws the 3x3 block of one card in the display rows.
   letter, number: const Letter&, const Number& - the position of the card */
void Board::updateDisplay(const Letter& letter, const Number& number) {
    const Card* card = cards[letter][number];
    for (int row = 0; row < CARD_WIDTH; ++row) {
        const std::string text = (faceUp[letter][number] && card != nullptr) ? (*card)(row) : FACE_DOWN;
        display[letter * CARD_SPACING + row].replace(number * CARD_SPACING, CARD_WIDTH, text);
    }
}

/* Prints the board using its current display mode.
   os: std::ostream& - the stream to print to
   board: const Board& - the board to print
   Returns: std::ostream& - the same stream */
std::ostream& operator<<(std::ostream& os, const Board& board) {
    board.getDisplay().print(os, board);
    return os;
}
