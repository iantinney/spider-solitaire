//
// Spider.hpp
// Spider-game controller
//
// Written by Ian Tinney on 11/29/25 for PA-4.
// Updated by Ian Tinney on 11/30/25 for PA-5.
//

#ifndef Spider_hpp
#define Spider_hpp

#include "Board.hpp"
#include "Deck.hpp"
#include "tools.hpp"

// Spider: interactive controller for the Spider solitaire game.
// Responsible for talking to the user, parsing commands, and
// delegating all game play to Board.
class Spider {
public:
    explicit Spider(long seedValue);

    // Main interactive loop. Reads commands from cin until the
    // player quits (Q), wins, or input is exhausted.
    void play();

private:
    const long initialSeed;

    // Owns the current game board. A new game replaces this with a
    // freshly constructed Board built from a new shuffled Deck.
    std::unique_ptr<Board> boardPtr;

    // Start a fresh game: construct and shuffle a new deck, then
    // construct a clean board from that deck.
    void startNewGame();

    // Session control helpers
    void runSession();
    void runSingleGame();

    // Command input and processing helpers
    bool readCommandLine(string& commandLineOut);
    void handleCommandLine(const string& commandLine);
    void handleDealCommand();
    void handleMoveCommand(istringstream& commandStream);
    void handleUndoCommand();

    // Disallow copying; Spider represents a single interactive session.
    Spider(const Spider&) = delete;
    Spider& operator=(const Spider&) = delete;
};

#endif /* Spider_hpp */
