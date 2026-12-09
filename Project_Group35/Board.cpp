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

/* Fills every position except the centre with a card from the shuffled CardDeck.
   All cards start face down. Throws NoMoreCards if the deck runs out. */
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

// Returns true if row and col (int, 0-4) are a card position: on the grid and not the centre C3.
bool Board::isValidPosition(int row, int col) {
    const int centre = SIZE / 2;
    const bool inGrid = row >= 0 && row < SIZE && col >= 0 && col < SIZE;
    return inGrid && !(row == centre && col == centre);
}

// Returns the 24 card positions row by row, A1 to E5 (std::vector<Position>).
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

// Throws OutOfRange if the Letter/Number is not a card position.
void Board::checkRange(const Letter& letter, const Number& number) {
    if (!isValidPosition(letter, number)) {
        throw OutOfRange();
    }
}

// Returns true if the card at the Letter/Number is face up. Throws OutOfRange for an invalid position.
bool Board::isFaceUp(const Letter& letter, const Number& number) const {
    checkRange(letter, number);
    return faceUp[letter][number];
}

// Turns the card at the Letter/Number face up. Returns false if it already was.
bool Board::turnFaceUp(const Letter& letter, const Number& number) {
    if (isFaceUp(letter, number)) {
        return false;
    }
    faceUp[letter][number] = true;
    faceUpOrder.push_back({ letter, number });
    updateDisplay(letter, number);
    return true;
}

// Turns the card at the Letter/Number face down. Returns false if it already was.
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

// Returns the Card* at the Letter/Number. Throws OutOfRange for an invalid position.
Card* Board::getCard(const Letter& letter, const Number& number) {
    checkRange(letter, number);
    return cards[letter][number];
}

// Read-only version of getCard.
const Card* Board::getCard(const Letter& letter, const Number& number) const {
    checkRange(letter, number);
    return cards[letter][number];
}

// Puts a Card* at the Letter/Number; whether it is face up does not change.
void Board::setCard(const Letter& letter, const Number& number, Card* card) {
    checkRange(letter, number);
    cards[letter][number] = card;
    updateDisplay(letter, number);
}

// Turns every card face down.
void Board::allFacesDown() {
    for (const Position& pos : allPositions()) {
        turnFaceDown(pos.letter, pos.number);
    }
}

// Returns one row (int, 0-18) of the screen display as a std::string.
const std::string& Board::getDisplayRow(int row) const {
    return display[row];
}

// Returns the face-up positions in the order they were turned up.
const std::vector<Position>& Board::getFaceUpPositions() const {
    return faceUpOrder;
}

// Returns the BoardDisplay that prints this board.
const BoardDisplay& Board::getDisplay() const {
    return *displayMode;
}

// Changes how the board is printed. The BoardDisplay must outlive the board.
void Board::setDisplay(const BoardDisplay* newDisplay) {
    displayMode = newDisplay;
}

// Redraws the 3x3 block of the card at the Letter/Number in the display rows.
void Board::updateDisplay(const Letter& letter, const Number& number) {
    const Card* card = cards[letter][number];
    for (int row = 0; row < CARD_WIDTH; ++row) {
        const std::string text = (faceUp[letter][number] && card != nullptr) ? (*card)(row) : FACE_DOWN;
        display[letter * CARD_SPACING + row].replace(number * CARD_SPACING, CARD_WIDTH, text);
    }
}

// Prints the board to os using its display mode, and returns os.
std::ostream& operator<<(std::ostream& os, const Board& board) {
    board.getDisplay().print(os, board);
    return os;
}
