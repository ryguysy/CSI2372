/* ExpertRules.cpp - implementation of ExpertRules and the animal powers */

#include "ExpertRules.h"

#include <algorithm>
#include <iostream>
#include <vector>
#include "Input.h"

namespace {

/* Returns true if both positions are the same square. */
bool samePosition(const Position& a, const Position& b) {
    return a.letter == b.letter && a.number == b.number;
}

/* Turns the card at the position face up or face down. */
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
        const Position other = readPosition("Swap with: ",
            [&](const Position& p) {
                return std::any_of(neighbours.begin(), neighbours.end(),
                    [&](const Position& n) { return samePosition(n, p); });
            },
            "That card is not next to the octopus.");

        Board& board = game.getBoard();
        Card* octopus = board.getCard(pos.letter, pos.number);
        Card* neighbour = board.getCard(other.letter, other.number);
        const bool octopusUp = board.isFaceUp(pos.letter, pos.number);
        const bool neighbourUp = board.isFaceUp(other.letter, other.number);
        board.setCard(pos.letter, pos.number, neighbour);
        board.setCard(other.letter, other.number, octopus);
        setFace(board, pos, neighbourUp);
        setFace(board, other, octopusUp);
        return false;
    }
};

/* Penguin: the player may turn another face-up card face down.
   Nothing happens if the penguin is the first card of the round. */
class PenguinPower : public CardPower {
public:
    bool apply(Game& game, ExpertRules&, const Position& pos) const override {
        const Board& board = game.getBoard();
        if (game.getPreviousCard() == nullptr || board.getFaceUpPositions().size() < 2) {
            return false;
        }
        if (!readYesNo("Penguin! Turn a face-up card face down?")) {
            return false;
        }
        const Position chosen = readPosition("Card to turn face down: ",
            [&](const Position& p) {
                return board.isFaceUp(p.letter, p.number) && !samePosition(p, pos);
            },
            "Choose a face-up card other than the penguin.");
        game.getBoard().turnFaceDown(chosen.letter, chosen.number);
        return false;
    }
};

/* Walrus: the player blocks a face-down card so the next player cannot choose it. */
class WalrusPower : public CardPower {
public:
    bool apply(Game& game, ExpertRules& rules, const Position&) const override {
        const Board& board = game.getBoard();
        if (board.getFaceUpPositions().size() >= Board::NUM_CARDS) {
            return false; // nothing left to block
        }
        const Position chosen = readPosition("Walrus! Choose a face-down card to block for the next player: ",
            [&](const Position& p) { return !board.isFaceUp(p.letter, p.number); },
            "Choose a face-down card.");
        rules.blockForNextPlayer(chosen);
        return false;
    }
};

/* Crab: the player must turn over another card right away. */
class CrabPower : public CardPower {
public:
    bool apply(Game&, ExpertRules&, const Position&) const override {
        std::cout << "Crab! Turn over another card right away.\n";
        return true;
    }
};

/* Turtle: the next player in the round is skipped. */
class TurtlePower : public CardPower {
public:
    bool apply(Game&, ExpertRules& rules, const Position&) const override {
        std::cout << "Turtle! The next player is skipped.\n";
        rules.skipNextPlayer();
        return false;
    }
};

}

/* Links each animal to its power. */
ExpertRules::ExpertRules() {
    powers[Octopus].reset(new OctopusPower());
    powers[Penguin].reset(new PenguinPower());
    powers[Walrus].reset(new WalrusPower());
    powers[Crab].reset(new CrabPower());
    powers[Turtle].reset(new TurtlePower());
}

/* Returns the next active player. A walrus block now applies to this player,
   and if a turtle was played, one player is skipped first. */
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

/* Returns true if the walrus blocked this position for the current player. */
bool ExpertRules::isBlocked(const Position& pos) const {
    return hasBlock && samePosition(pos, block);
}

/* Uses the power of the animal on the card at the position. */
bool ExpertRules::applyPower(Game& game, const Position& pos) {
    const FaceAnimal animal = *game.getCard(pos.letter, pos.number);
    return powers.at(animal)->apply(game, *this, pos);
}

void ExpertRules::blockForNextPlayer(const Position& pos) {
    hasPendingBlock = true;
    pendingBlock = pos;
}

void ExpertRules::skipNextPlayer() {
    skipNext = true;
}
