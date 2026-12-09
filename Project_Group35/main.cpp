/* main.cpp - Memoarrr! game loop.
   Asks for the game mode and players, then plays 7 rounds and prints the winner. */

#include <cstdlib>
#include <ctime>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "BoardDisplay.h"
#include "ExpertRules.h"
#include "Game.h"
#include "Input.h"
#include "Rules.h"
#include "RubisDeck.h"

namespace {

// Sides are given to players in this order.
const Side seatingOrder[] = { Side::top, Side::bottom, Side::left, Side::right };

// The 3 cards directly in front of each side, indexed like the Side enumeration.
const Position cardsInFront[4][3] = {
    { { A, Two }, { A, Three }, { A, Four } },   // top
    { { E, Two }, { E, Three }, { E, Four } },   // bottom
    { { B, One }, { C, One }, { D, One } },      // left
    { { B, Five }, { C, Five }, { D, Five } },   // right
};

/* Asks for the number of players and their names, and adds them to the game.
   game: Game& - the game to add the players to */
void addPlayers(Game& game) {
    const int count = readInt("Number of players (2-4): ", 2, 4);
    for (int i = 0; i < count; ++i) {
        const std::string name = readLine("Name of player " + std::to_string(i + 1) + ": ");
        game.addPlayer(Player(name, seatingOrder[i]));
    }
}

/* Pushes old output off the screen so other players cannot see it. */
void hideScreen() {
    std::cout << std::string(60, '\n');
}

/* Shows each player, one at a time, the 3 cards in front of them, then turns them back down.
   game: Game& - the game */
void revealCardsInFront(Game& game) {
    Board& board = game.getBoard();
    for (const Player& player : game.getPlayers()) {
        readLine(player.getName() + ", press Enter to secretly look at your cards (others look away)...");
        const Position* cards = cardsInFront[static_cast<int>(player.getSide())];
        for (int i = 0; i < 3; ++i) {
            board.turnFaceUp(cards[i].letter, cards[i].number);
        }
        std::cout << board << '\n';
        readLine("Memorize them, then press Enter to hide them...");
        board.allFacesDown();
        hideScreen();
    }
}

/* Checks whether there is a face-down card the current player is allowed to pick.
   game: const Game& - the game
   rules: const Rules& - the rules, used to check for blocked cards
   Returns: bool - true if at least one card can be picked */
bool hasCardToPick(const Game& game, const Rules& rules) {
    const Board& board = game.getBoard();
    const std::vector<Position>& positions = Board::allPositions();
    for (std::size_t i = 0; i < positions.size(); ++i) {
        if (!board.isFaceUp(positions[i].letter, positions[i].number) && !rules.isBlocked(positions[i])) {
            return true;
        }
    }
    return false;
}

/* Asks the player for a face-down card that is not blocked.
   game: const Game& - the game
   rules: const Rules& - the rules, used to check for blocked cards
   player: const Player& - the player choosing
   Returns: Position - the chosen card */
Position pickCard(const Game& game, const Rules& rules, const Player& player) {
    const Board& board = game.getBoard();
    const std::string prompt = player.getName() + ", choose a card to turn over (e.g. B4): ";
    Position pos = readPosition(prompt);
    while (board.isFaceUp(pos.letter, pos.number) || rules.isBlocked(pos)) {
        std::cout << "That card is already face up or is blocked. Choose another one.\n";
        pos = readPosition(prompt);
    }
    return pos;
}

/* Plays one player's turn. The player turns over a card; if it does not match they are out.
   If the card has a power (expert rules) it is used, and a crab makes the player go again.
   game: Game& - the game
   rules: Rules& - the rules
   player: Player& - the player whose turn it is */
void playTurn(Game& game, Rules& rules, Player& player) {
    bool playAgain = true;
    while (playAgain && player.isActive()) {
        playAgain = false;
        if (!hasCardToPick(game, rules)) {
            std::cout << "No cards left to turn over: " << player.getName() << " is out of this round.\n";
            player.setActive(false);
            break;
        }
        const Position pos = pickCard(game, rules, player);
        game.getBoard().turnFaceUp(pos.letter, pos.number);
        game.setCurrentCard(game.getCard(pos.letter, pos.number));

        if (!rules.isValid(game)) {
            std::cout << "No match: " << player.getName() << " is out of this round.\n";
            player.setActive(false);
        }
        std::cout << game;
        if (player.isActive()) {
            playAgain = rules.applyPower(game, pos);
        }
    }
}

/* Finds the only player still active at the end of a round.
   game: Game& - the game
   Returns: Player& - the round winner */
Player& roundWinner(Game& game) {
    const std::vector<Player>& players = game.getPlayers();
    for (std::size_t i = 0; i < players.size(); ++i) {
        if (players[i].isActive()) {
            return game.getPlayer(players[i].getSide());
        }
    }
    throw std::logic_error("No player left in the round");
}

/* Plays one round until a single player is left, then gives that player a rubis.
   game: Game& - the game
   rules: Rules& - the rules */
void playRound(Game& game, Rules& rules) {
    game.getBoard().allFacesDown();
    for (const Player& player : game.getPlayers()) {
        game.getPlayer(player.getSide()).setActive(true);
    }
    game.resetCards();
    rules.startRound();

    revealCardsInFront(game);
    std::cout << game;

    while (!rules.roundOver(game)) {
        const Player& next = rules.getNextPlayer(game);
        playTurn(game, rules, game.getPlayer(next.getSide()));
    }

    Player& winner = roundWinner(game);
    winner.addRubis(*RubisDeck::make_RubisDeck().getNext());
    std::cout << '\n' << winner.getName() << " wins round " << game.getRound() + 1 << "!\n";
    readLine("Press Enter to continue...");
    game.setRound(game.getRound() + 1);
}

/* Prints all players from fewest to most rubies, then the winner(s).
   game: const Game& - the finished game */
void printResults(const Game& game) {
    std::vector<Player> players = game.getPlayers();
    // Insertion sort: players with the same number of rubies keep their order.
    for (std::size_t i = 1; i < players.size(); ++i) {
        Player current = players[i];
        std::size_t j = i;
        while (j > 0 && players[j - 1].getNRubies() > current.getNRubies()) {
            players[j] = players[j - 1];
            --j;
        }
        players[j] = current;
    }

    std::cout << "\n===== Final score =====\n";
    for (Player& player : players) {
        player.setDisplayMode(true);
        std::cout << player << '\n';
    }

    const int best = players.back().getNRubies();
    std::cout << "\nWinner:";
    for (const Player& player : players) {
        if (player.getNRubies() == best) {
            std::cout << ' ' << player.getName();
        }
    }
    std::cout << " with " << rubiesText(best) << "!\n";
}

}

/* Sets up the game from the user's choices and runs the main game loop.
   Returns: int - 0 if the game finished normally, 1 on an error */
int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    try {
        std::cout << "Welcome to Memoarrr!\n\n";
        const bool expertDisplay = readYesNo("Play with expert display mode?");
        const bool expertRules = readYesNo("Play with expert rules mode?");

        ExpertBoardDisplay expertBoardDisplay;
        Rules baseRules;
        ExpertRules expertGameRules;
        Rules* rules = &baseRules;
        if (expertRules) {
            rules = &expertGameRules;
        }

        Game game;
        addPlayers(game);
        RubisDeck::make_RubisDeck().shuffle();
        if (expertDisplay) {
            game.getBoard().setDisplay(&expertBoardDisplay);
        }

        std::cout << game;
        while (!rules->gameOver(game)) {
            playRound(game, *rules);
        }
        printResults(game);
    } catch (const NoMoreCards&) {
        std::cerr << "Error: not enough cards to fill the board.\n";
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "\nGame ended: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
