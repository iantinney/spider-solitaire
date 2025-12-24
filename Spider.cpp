//
// Spider.cpp
// Spider-game controller
//
// Written by Ian Tinney on 11/29/25 for PA-4.
// Updated by Ian Tinney on 11/30/25 for PA-5.
//

#include "Spider.hpp"

// Used to abandon the current game and start a new one.
struct NewGameRequest {};

// Used to abandon current game and exit the application.
struct QuitRequest {};

static char normalizeCommandChar(char originalChar) {
    unsigned char asUnsigned = (unsigned char)originalChar;
    int upperInt = toupper(asUnsigned);
    char upperChar = (char)upperInt;
    return upperChar;
}

static bool parseCommandToken(const string& token, char& commandOut) {
    if (token.empty()) {
        return false;
    }
    commandOut = normalizeCommandChar(token[0]);
    return true;
}

Spider::Spider(long seedValue)
    : initialSeed(seedValue), boardPtr(nullptr) {
    // main seeds the random number generator
    startNewGame();
}

void Spider::startNewGame() {
    Deck deck;
    deck.shuffle();
    // Board copies the deck into its internal stock and deals.
    boardPtr.reset(new Board(deck));
}

void Spider::play() {
    if (!boardPtr) {
        fatal("Spider::play: board not initialized");
    }
    cout << "Spider solitaire. Seed = " << initialSeed << '\n';
    boardPtr->print(cout);
    runSession();
}

void Spider::runSession() {
    for (;;) {
        try {
            runSingleGame();
            // If runSingleGame returns normally, the player has reached
            // end-of-input without an explicit Q. Treat this as quit.
            cout << "Game over.\n";
            return;
        } catch (const NewGameRequest&) {
            startNewGame();
            cout << "New game started. Seed = " << initialSeed << '\n';
            boardPtr->print(cout);
        } catch (const QuitRequest&) {
            cout << "Game over.\n";
            return;
        }
    }
}

void Spider::runSingleGame() {
    while (true) {
        string commandLine;
        bool haveCommand = readCommandLine(commandLine);
        if (!haveCommand) {
            cout << "\nEnd of input. Quitting game.\n";
            throw QuitRequest();
        }
        handleCommandLine(commandLine);
    }
}

bool Spider::readCommandLine(string& commandLineOut) {
    while (true) {
        if (!cin) {
            return false;
        }

        cout << "> ";
        string rawLine;
        if (!getline(cin, rawLine)) {
            return false;
        }

        size_t index = 0;
        while (index < rawLine.size() &&
               isspace((unsigned char)rawLine[index])) {
            ++index;
        }
        if (index == rawLine.size()) {
            continue; // blank line
        }
        if (rawLine[index] == '#') {
            continue; // anticipating possible comment line
        }

        commandLineOut = rawLine.substr(index);
        return true;
    }
}

void Spider::handleCommandLine(const string& commandLine) {
    istringstream commandStream(commandLine);
    string commandToken;
    if (!(commandStream >> commandToken)) {
        return;
    }

    char commandLetter;
    if (!parseCommandToken(commandToken, commandLetter)) {
        cout << "Spider: invalid command\n";
        return;
    }

    switch (commandLetter) {
    case 'B':
        throw NewGameRequest();

    case 'Q':
        throw QuitRequest();

    case 'D':
        handleDealCommand();
        break;

    case 'M':
        handleMoveCommand(commandStream);
        break;

    case 'Z':
        handleUndoCommand();
        break;

    default:
        cout << "Spider: unknown command\n";
        break;
    }
}

void Spider::handleDealCommand() {
    try {
        boardPtr->dealRow();
        boardPtr->print(cout);
        if (boardPtr->isWon()) {
            cout << "Congratulations, you win!\n";
            throw QuitRequest();
        }
    } catch (const GameError& gameError) {
        cout << "Spider: " << gameError.what() << '\n';
    }
}

void Spider::handleMoveCommand(istringstream& commandStream) {
    int sourcePileIndex = 0;
    int destinationPileIndex = 0;
    int cardCountToMove = 0;

    if (!(commandStream >> sourcePileIndex >> destinationPileIndex >>
          cardCountToMove)) {
        cout << "Spider: bad M command; "
             << "expected three integers\n";
        return;
    }

    if (sourcePileIndex < 1 ||
        sourcePileIndex > Board::PILES_PER_TABLEAU ||
        destinationPileIndex < 1 ||
        destinationPileIndex > Board::PILES_PER_TABLEAU) {
        cout << "Spider: pile index out of range\n";
        return;
    }

    if (cardCountToMove < 1 || cardCountToMove > 13) {
        cout << "Spider: card count must be between 1 and 13\n";
        return;
    }

    try {
        boardPtr->moveCards(cardCountToMove,
                            boardPtr->stk[sourcePileIndex - 1],
                            boardPtr->stk[destinationPileIndex - 1]);
        boardPtr->print(cout);
        if (boardPtr->isWon()) {
            cout << "Congratulations, you win!\n";
            throw QuitRequest();
        }
    } catch (const GameError& gameError) {
        cout << "Spider: " << gameError.what() << '\n';
    }
}

void Spider::handleUndoCommand() {
    try {
        boardPtr->undoLastAction();
        boardPtr->print(cout);
    } catch (const GameError& gameError) {
        cout << "Spider: " << gameError.what() << '\n';
    }
}

