/* Board.cpp - implementation of Board */

#include "Board.h"

#include <algorithm>
#include "BoardDisplay.h"
#include "CardDeck.h"

namespace {

const int CARD_WIDTH = 3;     // a card is 3x3 characters
const int CARD_SPACING = 4;   // card width plus one space
const std::string FACE_DOWN = "zzz";

}

/* Fills every position except the centre with a card from the shuffled deck.
   Throws NoMoreCards if the deck runs out. */
Board::Board() : displayMode(std::make_shared<BoardDisplay>()) {
    for (std::string& row : display) {
        row = std::string(DISPLAY_ROWS, ' ');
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

/* Returns true if the position is on the grid and is not the empty centre. */
bool Board::isValidPosition(int row, int col) {
    const int centre = SIZE / 2;
    const bool inGrid = row >= 0 && row < SIZE && col >= 0 && col < SIZE;
    return inGrid && !(row == centre && col == centre);
}

/* Returns the 24 card positions, row by row (A1, A2, ..., E5). */
const std::vector<Position>& Board::allPositions() {
    static const std::vector<Position> positions = [] {
        std::vector<Position> result;
        for (int row = 0; row < SIZE; ++row) {
            for (int col = 0; col < SIZE; ++col) {
                if (isValidPosition(row, col)) {
                    result.push_back({ static_cast<Letter>(row), static_cast<Number>(col) });
                }
            }
        }
        return result;
    }();
    return positions;
}

/* Throws OutOfRange if the position is not a card position. */
void Board::checkRange(const Letter& letter, const Number& number) {
    if (!isValidPosition(letter, number)) {
        throw OutOfRange();
    }
}

/* Returns true if the card at the position is face up. */
bool Board::isFaceUp(const Letter& letter, const Number& number) const {
    checkRange(letter, number);
    return faceUp[letter][number];
}

/* Turns the card face up. Returns false if it was already face up. */
bool Board::turnFaceUp(const Letter& letter, const Number& number) {
    if (isFaceUp(letter, number)) {
        return false;
    }
    faceUp[letter][number] = true;
    faceUpOrder.push_back({ letter, number });
    updateDisplay(letter, number);
    return true;
}

/* Turns the card face down. Returns false if it was already face down. */
bool Board::turnFaceDown(const Letter& letter, const Number& number) {
    if (!isFaceUp(letter, number)) {
        return false;
    }
    faceUp[letter][number] = false;
    faceUpOrder.erase(std::remove_if(faceUpOrder.begin(), faceUpOrder.end(),
        [&](const Position& p) { return p.letter == letter && p.number == number; }),
        faceUpOrder.end());
    updateDisplay(letter, number);
    return true;
}

/* Returns the card at the position. */
Card* Board::getCard(const Letter& letter, const Number& number) {
    checkRange(letter, number);
    return cards[letter][number];
}

/* Returns the card at the position (read only). */
const Card* Board::getCard(const Letter& letter, const Number& number) const {
    checkRange(letter, number);
    return cards[letter][number];
}

/* Puts a card at the position. */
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

/* Returns one of the 19 rows of the screen display. */
const std::string& Board::getDisplayRow(int row) const {
    return display[row];
}

/* Returns the face-up positions in the order they were turned up. */
const std::vector<Position>& Board::getFaceUpPositions() const {
    return faceUpOrder;
}

/* Returns the object that prints this board. */
const BoardDisplay& Board::getDisplay() const {
    return *displayMode;
}

/* Changes how the board is printed. */
void Board::setDisplay(std::shared_ptr<const BoardDisplay> newDisplay) {
    displayMode = newDisplay;
}

/* Redraws the 3x3 block of one card in the display rows. */
void Board::updateDisplay(const Letter& letter, const Number& number) {
    const Card* card = cards[letter][number];
    for (int row = 0; row < CARD_WIDTH; ++row) {
        const std::string text = (faceUp[letter][number] && card != nullptr) ? (*card)(row) : FACE_DOWN;
        display[letter * CARD_SPACING + row].replace(number * CARD_SPACING, CARD_WIDTH, text);
    }
}

/* Prints the board using its current display mode. */
std::ostream& operator<<(std::ostream& os, const Board& board) {
    board.getDisplay().print(os, board);
    return os;
}
