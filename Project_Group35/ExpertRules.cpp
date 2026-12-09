/* ExpertRules.cpp - implementation of ExpertRules and the animal powers */

#include "ExpertRules.h"

#include <iostream>
#include <vector>
#include "Input.h"

namespace {

/* a, b: const Position& - two positions
   Returns: bool - true if both are the same square */
bool samePosition(const Position& a, const Position& b) {
    return a.letter == b.letter && a.number == b.number;
}

/* Checks whether a position is in a list.
   list: const std::vector<Position>& - the positions to search
   pos: const Position& - the position to look for
   Returns: bool - true if pos is in the list */
bool contains(const std::vector<Position>& list, const Position& pos) {
    for (std::size_t i = 0; i < list.size(); ++i) {
        if (samePosition(list[i], pos)) {
            return true;
        }
    }
    return false;
}

/* Turns a card face up or face down.
   board: Board& - the board
   pos: const Position& - the position of the card
   up: bool - true for face up, false for face down */
void setFace(Board& board, const Position& pos, bool up) {
    if (up) {
        board.turnFaceUp(pos.letter, pos.number);
    } else {
        board.turnFaceDown(pos.letter, pos.number);
    }
}

/* Octopus: swaps with a card next to it in the same row or column.
   Each card keeps its own face-up/face-down state. */
class OctopusPower : public CardPower {
public:
    /* game: Game& - the game
       pos: const Position& - where the octopus is
       Returns: bool - false (no extra card) */
    bool apply(Game& game, ExpertRules&, const Position& pos) const override {
        const int offsets[4][2] = { { -1, 0 }, { 1, 0 }, { 0, -1 }, { 0, 1 } };
        std::vector<Position> neighbours;
        for (const auto& offset : offsets) {
            const int row = pos.letter + offset[0];
            const int col = pos.number + offset[1];
            if (Board::isValidPosition(row, col)) {
                neighbours.push_back({ static_cast<Letter>(row), static_cast<Number>(col) });
            }
        }

        std::cout << "Octopus! It swaps places with an adjacent card:";
        for (const Position& n : neighbours) {
            std::cout << ' ' << toString(n);
        }
        std::cout << '\n';
        Position other = readPosition("Swap with: ");
        while (!contains(neighbours, other)) {
            std::cout << "That card is not next to the octopus.\n";
            other = readPosition("Swap with: ");
        }

        Board& board = game.getBoard();
        Card* octopus = board.getCard(pos.letter, pos.number);
        Card* neighbour = board.getCard(other.letter, other.number);
        const bool octopusUp = board.isFaceUp(pos.letter, pos.number);
        const bool neighbourUp = board.isFaceUp(other.letter, other.number);
        board.setCard(pos.letter, pos.number, neighbour);
        board.setCard(other.letter, other.number, octopus);
        setFace(board, pos, neighbourUp);
        setFace(board, other, octopusUp);
        std::cout << board << '\n';
        return false;
    }
};

/* Penguin: the player may turn another face-up card face down.
   Nothing happens if the penguin is the first card of the round. */
class PenguinPower : public CardPower {
public:
    /* game: Game& - the game
       pos: const Position& - where the penguin is
       Returns: bool - false (no extra card) */
    bool apply(Game& game, ExpertRules&, const Position& pos) const override {
        const Board& board = game.getBoard();
        if (game.getPreviousCard() == nullptr || board.getFaceUpPositions().size() < 2) {
            return false;
        }
        if (!readYesNo("Penguin! Turn a face-up card face down?")) {
            return false;
        }
        Position chosen = readPosition("Card to turn face down: ");
        while (!board.isFaceUp(chosen.letter, chosen.number) || samePosition(chosen, pos)) {
            std::cout << "Choose a face-up card other than the penguin.\n";
            chosen = readPosition("Card to turn face down: ");
        }
        game.getBoard().turnFaceDown(chosen.letter, chosen.number);
        std::cout << board << '\n';
        return false;
    }
};

/* Walrus: the player blocks a face-down card so the next player cannot choose it. */
class WalrusPower : public CardPower {
public:
    /* game: Game& - the game
       rules: ExpertRules& - where the block is stored
       Returns: bool - false (no extra card) */
    bool apply(Game& game, ExpertRules& rules, const Position&) const override {
        const Board& board = game.getBoard();
        if (board.getFaceUpPositions().size() >= Board::NUM_CARDS) {
            return false; // nothing left to block
        }
        const std::string prompt = "Walrus! Choose a face-down card to block for the next player: ";
        Position chosen = readPosition(prompt);
        while (board.isFaceUp(chosen.letter, chosen.number)) {
            std::cout << "Choose a face-down card.\n";
            chosen = readPosition(prompt);
        }
        rules.blockForNextPlayer(chosen);
        return false;
    }
};

/* Crab: the player must turn over another card right away. */
class CrabPower : public CardPower {
public:
    /* Returns: bool - true (the player must turn over another card) */
    bool apply(Game&, ExpertRules&, const Position&) const override {
        std::cout << "Crab! Turn over another card right away.\n";
        return true;
    }
};

/* Turtle: the next player in the round is skipped. */
class TurtlePower : public CardPower {
public:
    /* rules: ExpertRules& - where the skip is stored
       Returns: bool - false (no extra card) */
    bool apply(Game&, ExpertRules& rules, const Position&) const override {
        std::cout << "Turtle! The next player is skipped.\n";
        rules.skipNextPlayer();
        return false;
    }
};

// One object for each power.
CrabPower crabPower;
PenguinPower penguinPower;
OctopusPower octopusPower;
TurtlePower turtlePower;
WalrusPower walrusPower;

// The power of each animal, in the same order as the FaceAnimal enumeration.
const CardPower* const powers[] = { &crabPower, &penguinPower, &octopusPower, &turtlePower, &walrusPower };

}

/* Finds whose turn it is. A walrus block now applies to this player,
   and if a turtle was played, one player is skipped first.
   game: const Game& - the game, used for its players
   Returns: const Player& - the next active player */
const Player& ExpertRules::getNextPlayer(const Game& game) {
    hasBlock = hasPendingBlock;
    block = pendingBlock;
    hasPendingBlock = false;
    if (skipNext) {
        skipNext = false;
        std::cout << Rules::getNextPlayer(game).getName() << " is skipped.\n";
    }
    return Rules::getNextPlayer(game);
}

/* Clears any block or skip left over from the last round. */
void ExpertRules::startRound() {
    hasPendingBlock = hasBlock = skipNext = false;
}

/* pos: const Position& - a card position
   Returns: bool - true if a walrus blocked it for the current player */
bool ExpertRules::isBlocked(const Position& pos) const {
    return hasBlock && samePosition(pos, block);
}

/* Uses the power of the animal on the card just turned over.
   game: Game& - the game
   pos: const Position& - where the card was turned over
   Returns: bool - true if the player must turn over another card (crab) */
bool ExpertRules::applyPower(Game& game, const Position& pos) {
    const FaceAnimal animal = *game.getCard(pos.letter, pos.number);
    return powers[animal]->apply(game, *this, pos);
}

/* Blocks a card for the next player (walrus).
   pos: const Position& - the card to block */
void ExpertRules::blockForNextPlayer(const Position& pos) {
    hasPendingBlock = true;
    pendingBlock = pos;
}

/* Makes the next player lose their turn (turtle). */
void ExpertRules::skipNextPlayer() {
    skipNext = true;
}
