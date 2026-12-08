Student Name: Ryan Saint-Yves
Student Number: 300363801

Student Name: Isaiah Kwapisz
Student Number: 300377196

Course Code: CSI2372A

C++ console implementation of the memory card game Memoarrr! for the CSI2372 project.
Includes the base game, the expert display mode and the expert rules mode
(the two expert modes can be combined).

Build (must be C++14, because the project requires std::random_shuffle,
which was removed in C++17):
    g++ -std=c++14 -o memoarrr *.cpp

Run:
    ./memoarrr

Files:
    Card, Rubis              - a memory card and a ruby reward
    DeckFactory              - abstract deck template (header only)
    CardDeck, RubisDeck      - the single 25-card deck and 7-rubis deck
    Board                    - the 5x5 board and its 19-row screen display
    BoardDisplay             - prints the board (normal grid or expert display)
    Player                   - a player's name, side, status and rubies
    Game                     - the board, players, round and current/previous card
    Rules                    - base game rules
    ExpertRules              - expert rules mode (animal powers)
    Input                    - helpers that read and check user input
    main.cpp                 - the game loop
    IMPLEMENTATION_NOTES.md  - how the program is designed and why
