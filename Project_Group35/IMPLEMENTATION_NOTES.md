# Memoarrr! – Implementation Notes

This document explains how the program is organized and the decisions made where the
project specification left something open.

## Building and running

```
g++ -std=c++14 -o memoarrr *.cpp
./memoarrr
```

The game first asks two yes/no questions (expert display mode, expert rules mode), so all
four combinations can be played: base, expert display, expert rules, or both. Then it asks
for the number of players (2–4) and their names.

C++14 is required because the specification asks for `std::random_shuffle`, which was
removed in C++17. With g++ it produces a "deprecated" warning, which is expected.

## Classes

| Class | Role |
|---|---|
| `Card` | One animal on one background. Private constructor; only `CardDeck` (friend) creates cards. `operator()(row)` returns one row of the 3x3 display. Converts to `FaceAnimal` and `FaceBackground`. |
| `Rubis` | A reward worth 1–4 rubies. Private constructor; only `RubisDeck` (friend) creates them. Converts to `int`. |
| `DeckFactory<C>` | Abstract deck template. Stores the items in a `std::vector<C*>` and an index `next`. `getNext()` returns the next item or `nullptr`; `shuffle()` uses `std::random_shuffle`. The destructor is pure virtual, which makes the class abstract, and the constructor is protected. The deck owns its items and deletes them in its destructor. |
| `CardDeck` | Builds all 25 animal/background combinations. `make_CardDeck()` returns a function-local `static`, so the same deck is returned every time (singleton). The constructor is private and the copy constructor and assignment are deleted, so no other `CardDeck` can exist. |
| `RubisDeck` | Builds the 7 rubis cards (three 1s, two 2s, one 3, one 4). Singleton like `CardDeck`. |
| `Board` | Holds a 5x5 grid of `Card*`, a matching grid of face-up flags, and the 19 strings of the screen display. Every method that changes a card or its state redraws that card's 3x3 block in the display strings. Invalid positions (outside the grid or the empty centre C3) throw `OutOfRange`. |
| `BoardDisplay` / `ExpertBoardDisplay` | How the board is printed (see "Expert display mode"). |
| `Player` | Name, side, active flag, ruby count and display mode. Printing shows `Name: left (active)` during the game and `Name: 3 rubies` at the end. |
| `Game` | Owns the `Board`, the players, the round number, and pointers to the previous and current card. Prints the round, the board and all players. |
| `Rules` | Base-game rules: `isValid`, `gameOver`, `roundOver`, `getNextPlayer`, plus hooks for the expert rules. |
| `ExpertRules` | Expert rules mode (see below). |
| `Input` | Reads lines, numbers, y/n answers and positions like `B4`, asking again until the input is valid. |

## Interface changes and why they follow the specification

The specification allows adding `const`, constructors/destructors, getters/setters and
private/protected members. The changes made were:

- **`const` added** to getters such as `Player::isActive`, `Player::getSide`,
  `Game::getRound`, `Game::getPreviousCard`, `Game::getCurrentCard`, and to the `Rules`
  checks. This is required: `Rules::isValid(const Game&)` can only call `const` methods
  on the game.
- **Getters/setters added**: `Player::getDisplayMode`, `Game::setRound`,
  `Game::getPlayers`, `Game::getBoard`, `Game::resetCards`, `Board::getDisplayRow`,
  `Board::getFaceUpPositions`, `Board::setDisplay`, and `const` versions of
  `Game::getPlayer` and `Board::getCard`.
- **`Player(name, side)` constructor** added.
- **Virtual hooks in `Rules`** (`getNextPlayer`, `startRound`, `isBlocked`,
  `applyPower`) so `ExpertRules` can change the behaviour without any `if (expert)`
  checks in the game loop. In the base game these hooks do nothing.
- **`Position` struct** in `Board.h`, which is simply a `Letter` and a `Number` together.
  It is used for input and the expert modes so positions don't have to be passed as two
  separate values everywhere.

## Avoiding switch statements and branching

The specification asks to avoid `switch`/branching where possible:

- Card letters come from lookup arrays indexed by the enum (`animalInitials[animal]`).
- Player side names come from a lookup array indexed by `Side`.
- The cards in front of each player come from a table indexed by `Side`.
- The two display modes are two classes (`BoardDisplay`, `ExpertBoardDisplay`) chosen once
  at startup (strategy pattern), not checked every time the board is printed.
- The rules are two classes (`Rules`, `ExpertRules`) chosen once at startup.
- Each animal power is its own class (`OctopusPower`, `PenguinPower`, ...) derived from the
  abstract class `CardPower`. `ExpertRules.cpp` keeps an array of `CardPower*` indexed by
  `FaceAnimal`, so the power of the card that was turned over is found with
  `powers[animal]`, and the right `apply` is chosen through the virtual function.
- The display mode and the rules are chosen once in `main` by pointing a base-class pointer
  (`const BoardDisplay*`, `Rules*`) at the right object.

## Game flow (main.cpp)

`main` follows the pseudo-code from the specification:

1. Ask for the modes, the number of players and their names. Players are seated in the
   order top, bottom, left, right.
2. While `Rules::gameOver` is false, play a round:
   - turn all cards face down and make every player active;
   - clear the current and previous card (`Game::resetCards`);
   - let each player secretly look at the 3 cards in front of them;
   - while `Rules::roundOver` is false, the next player takes a turn;
   - the last active player draws a rubis from the `RubisDeck`.
3. Print the players sorted from fewest to most rubies, then the winner.

## Decisions where the specification was open

- **The 3 cards in front of each player**: top = A2 A3 A4, bottom = E2 E3 E4,
  left = B1 C1 D1, right = B5 C5 D5 (the middle three cards of that side's edge).
- **Showing them "secretly"** in a console: the player presses Enter, the 3 cards are shown,
  they press Enter again, and the screen is pushed away with blank lines before the next
  player looks.
- **Which card a player must match**: always the last card turned over, which is what
  `Game::getPreviousCard()` / `getCurrentCard()` describe. If a player turns over a card
  that does not match, they are out and the next player must match that new card.
- **The first card of a round** always matches (there is no previous card).
- **No cards left**: if the active player has no face-down card they can pick, they lose
  and are out of the round, as the specification says.
- **One card is left out**: the board has 24 positions and there are 25 cards, so the deck
  is shuffled and the last card is simply never dealt.
- **Rubies**: there are exactly 7 rubis cards for 7 rounds, so each round winner draws one
  and the deck never runs out. The total handed out is always 14.
- **Output after a turn**: the game (board and players) is printed once after each card is
  turned over. The octopus and penguin powers change the board, so the board is printed
  again after they are used.
- **Ties**: if several players finish with the most rubies, they are all listed as winners.
- **`getRound()`** returns 0–6 during play and becomes 7 after the last round, which is
  what `Rules::gameOver` checks.
- **Input** is read one line at a time with `std::getline`, so bad input (letters instead
  of numbers, extra characters) never leaves `std::cin` in a broken state. If input ends
  (e.g. end of file), the program stops cleanly.

## Expert display mode

`Board` keeps a list of face-up positions in the order they were turned over.
`ExpertBoardDisplay` prints only those cards side by side, with their positions underneath:

```
yyy yyy bbb bbb
yWy yPy bPb bTb
yyy yyy bbb bbb
A1  D1  B4  D3
```

The mode is chosen once with `Board::setDisplay`, so the rest of the program just uses
`std::cout << board` and does not need to know which mode is active.

## Expert rules mode

A power is only used when the card was a valid match; a player who is out does not get the
power.

- **Octopus**: the player picks one of the adjacent cards (same row or column, not the empty
  centre). The two cards change places, and each keeps its own face-up/face-down state.
- **Penguin**: the player may (y/n) turn another face-up card face down. Nothing happens if
  the penguin is the first card of the round. The penguin itself can't be chosen, so the
  card the next player has to match stays visible.
- **Walrus**: the player picks a face-down card. The next player cannot choose that card on
  their turn. The block is stored as "pending" and moves onto the next player when
  `getNextPlayer` is called, then is cleared after that player.
- **Crab**: `applyPower` returns `true`, so the same player turns over another card right
  away. That card must match the crab, or the player is out.
- **Turtle**: the next active player is skipped (they don't turn a card and can't lose).
  `ExpertRules::getNextPlayer` calls the base version once to skip, then again for the
  real next player. With only two players left, this means the same player goes again.
- Blocks and skips are cleared at the start of each round (`startRound`).

## Testing

The game was run with scripted input for all four mode combinations with 2 and 4 players.
Every game finished all 7 rounds, the ruby totals added up to 14, and in expert rules mode
every animal power was triggered.
