//
// Board.cpp
// Spider-board
//
// Created by Ian Tinney on 10/21/25.
// Updated by Ian Tinney on 10/31/25 for PA-3.
// Updated by Ian Tinney on 11/29/25 for PA-4.
// Updated by Ian Tinney on 11/30/25 for PA-5.
//
// --------------------------------------------------------------

#include "Board.hpp"

Board::Board(Deck& src) : stock(src), stk(tableau) {
    // Deal 44 face down: piles 0–3 get 5; 4–9 get 4
    for (int col = 0; col < Board::PILES_PER_TABLEAU; ++col) {
        int hidden = (col < 4) ? 5 : 4;
        for (int count = 0; count < hidden; ++count) {
            tableau[col].pushDown(stock.deal());
        }
    }
    // Then one face-up to each pile
    for (int col = 0; col < Board::PILES_PER_TABLEAU; ++col) {
        tableau[col].pushUp(stock.deal());
    }
}

// ---------------------------- PA-3 operations
// ----------------------------

void Board::moveCards(int cardCountToMove, Pile& sourcePile,
                      Pile& destinationPile) {
    if (&sourcePile == &destinationPile) {
        throw GameError("Board::moveCards: source equals destination");
    }
    if (cardCountToMove <= 0) {
        throw GameError("Board::moveCards: count must be positive");
    }
    if (sourcePile.up() < cardCountToMove) {
        throw GameError("Board::moveCards: insufficient visible cards");
    }

    // Two-phase protocol: first ask the piles about legality without
    // changing the board.
    Card bottomCard;
    if (!sourcePile.hasTopRun(cardCountToMove, bottomCard)) {
        throw GameError(
            "Board::moveCards: top cards do not form a run");
    }
    if (!destinationPile.canAcceptRun(bottomCard)) {
        throw GameError(
            "Board::moveCards: destination cannot accept this run");
    }

    // At this point, the move is known to be legal. Compute tableau
    // indices and record the user move for undo before mutating.
    int srcIndex = tableauIndexFor(sourcePile);
    int dstIndex = tableauIndexFor(destinationPile);

    UndoFrame frame;
    PrimitiveOp moveOp;
    moveOp.kind = PrimitiveOpKind::MoveRun;
    moveOp.srcCol = srcIndex;
    moveOp.dstCol = dstIndex;
    moveOp.cardCount = cardCountToMove;
    frame.operations.push_back(moveOp);

    tableau[srcIndex].moveTopVisiblesTo(tableau[dstIndex],
                                        cardCountToMove);

    // Apply and record automatic Spider actions (flips and completed
    // suits) that occur as a consequence of this move.
    applyAutomaticActions(frame);

    // At this point, frame fully describes everything that changed
    // because of this user move.
    undoStack.push_back(std::move(frame));
}

void Board::dealRow() {
    if (stock.remaining() < PILES_PER_TABLEAU) {
        throw GameError("Board::dealRow: fewer than 10 cards in stock");
    }

    UndoFrame frame;

    for (int columnIndex = 0; columnIndex < PILES_PER_TABLEAU;
         ++columnIndex) {
        PrimitiveOp dealOp;
        dealOp.kind = PrimitiveOpKind::DealCardToColumn;
        dealOp.srcCol = columnIndex;
        dealOp.dstCol = -1;
        dealOp.cardCount = 1;
        frame.operations.push_back(dealOp);
        tableau[columnIndex].pushUp(stock.deal());
    }

    // A deal changes the board; enforce automatic Spider rules.
    applyAutomaticActions();

    // Andnow record rules for undo
    undoStack.push_back(std::move(frame));
}

void Board::revealCard(Pile& targetPile) {
    if (targetPile.up() > 0) {
        throw GameError("Board::revealCard: top already visible");
    }
    if (targetPile.down() == 0) {
        throw GameError("Board::revealCard: pile is empty");
    }
    targetPile.revealOne();
}

void Board::removeFullSuit(Pile& targetPile) {
    if (targetPile.up() < 13) {
        throw GameError(
            "Board::removeFullSuit: fewer than 13 visible cards");
    }
    // Move exactly 13 visible cards (spec defers suit/run checking)
    Pile finishedRun;
    targetPile.moveTopVisiblesTo(finishedRun, 13);
    foundation.push_back(finishedRun); // vector<Pile> keeps ownership
}

bool Board::isWon() const {
    int foundationCardCount = 0;
    for (size_t foundationIndex = 0;
         foundationIndex < foundation.size(); ++foundationIndex) {
        foundationCardCount += foundation[foundationIndex].up();
    }
    if (foundationCardCount != Deck::DECK_SIZE)
        return false;
    // Nothing left visible or hidden on tableau
    for (int columnIndex = 0; columnIndex < PILES_PER_TABLEAU;
         ++columnIndex) {
        if (tableau[columnIndex].up() != 0)
            return false;
        if (tableau[columnIndex].down() != 0)
            return false;
    }
    // All cards consumed from stock
    if (stock.remaining() != 0)
        return false;
    return true;
}
void Board::applyAutomaticActions() {
    // For PA-3/4 compatibility: apply automatic actions without
    // recording an undo frame.
    UndoFrame frame;
    applyAutomaticActions(frame);
}

void Board::applyAutomaticActions(UndoFrame& frame) {
    // Keep applying the automatic rules until no further changes occur.
    bool changed = true;
    while (changed) {
        changed = false;

        // 1. If the top card on any non-empty pile is hidden, turn it
        // over.
        for (int columnIndex = 0; columnIndex < PILES_PER_TABLEAU;
             ++columnIndex) {
            Pile& pile = tableau[columnIndex];
            if (pile.up() == 0 && pile.down() > 0) {
                PrimitiveOp flipOp;
                flipOp.kind = PrimitiveOpKind::RevealTopCard;
                flipOp.srcCol = columnIndex;
                flipOp.dstCol = -1;
                flipOp.cardCount = 1;
                frame.operations.push_back(flipOp);

                pile.revealOne();
                changed = true;
            }
        }

        // 2. Move any completed 13-card runs from the tableau to the
        // foundation.
        for (int columnIndex = 0; columnIndex < PILES_PER_TABLEAU;
             ++columnIndex) {
            Pile& pile = tableau[columnIndex];
            // A single pile can contain more than one completed suit at
            // the top.
            while (pile.up() >= 13) {
                Card bottomCard;
                if (!pile.hasTopRun(13, bottomCard)) {
                    break;
                }

                PrimitiveOp suitOp;
                suitOp.kind = PrimitiveOpKind::MoveSuitToFoundation;
                suitOp.srcCol = columnIndex;
                suitOp.dstCol = -1;
                suitOp.cardCount = 13;
                frame.operations.push_back(suitOp);

                removeFullSuit(pile);
                changed = true;
            }
        }
    }
}

int Board::tableauIndexFor(const Pile& pile) const {
    for (int tabIdx = 0; tabIdx < PILES_PER_TABLEAU; ++tabIdx) {
        if (&tableau[tabIdx] == &pile) {
            return tabIdx;
        }
    }
    // If this ever happens, it's a programmer error
    fatal("Board::tableauIndexFor: pile not in tableau");
    return 0;
}


void Board::undoLastAction() {
    if (undoStack.empty()) {
        throw GameError("Board::undoLastAction: no actions to undo");
    }

    UndoFrame frame = std::move(undoStack.back());
    undoStack.pop_back();

    for (auto opIter = frame.operations.rbegin();
         opIter != frame.operations.rend(); ++opIter) {
        undoPrimitive(*opIter);
    }
}

void Board::undoPrimitive(const PrimitiveOp& op) {
    switch (op.kind) {
    case PrimitiveOpKind::MoveRun: {
        int srcIndex = op.srcCol;
        int dstIndex = op.dstCol;
        int count = op.cardCount;
        if (srcIndex < 0 || srcIndex >= PILES_PER_TABLEAU ||
            dstIndex < 0 || dstIndex >= PILES_PER_TABLEAU) {
            fatal("Board::undoPrimitive: MoveRun indices out of range");
        }
        tableau[dstIndex].moveTopVisiblesTo(tableau[srcIndex], count);
        break;
    }
    case PrimitiveOpKind::DealCardToColumn: {
        int col = op.srcCol;
        if (col < 0 || col >= PILES_PER_TABLEAU) {
            fatal(
                "Board::undoPrimitive: DealCardToColumn index out of range");
        }
        Card dealt = tableau[col].popTopVisible();
        stock.putBackOnTop(dealt);
        break;
    }
    case PrimitiveOpKind::RevealTopCard: {
        int col = op.srcCol;
        if (col < 0 || col >= PILES_PER_TABLEAU) {
            fatal(
                "Board::undoPrimitive: RevealTopCard index out of range");
        }
        tableau[col].hideOne();
        break;
    }
    case PrimitiveOpKind::MoveSuitToFoundation: {
        int col = op.srcCol;
        if (col < 0 || col >= PILES_PER_TABLEAU) {
            fatal("Board::undoPrimitive: MoveSuitToFoundation index "
                  "out of range");
        }
        if (foundation.empty()) {
            fatal("Board::undoPrimitive: foundation empty");
        }
        Pile& suitPile = foundation.back();
        // Expect exactly op.cardCount cards (13) in this completed suit.
        suitPile.moveTopVisiblesTo(tableau[col], op.cardCount);
        foundation.pop_back();
        break;
    }
    }
}

// ------------------------- print helpers
void Board::print(ostream& out) const {
    if (hasAnyFoundationCards()) {
        printFoundationSection(out);
    }
    printTableauHeader(out);
    const int maxHeight = computeMaxHeight();
    printTableauRows(out, maxHeight);
}

int Board::computeMaxHeight() const {
    int maxHeight = 0;
    for (int columnIndex = 0; columnIndex < Board::PILES_PER_TABLEAU;
         ++columnIndex) {
        const int columnHeight =
            tableau[columnIndex].down() + tableau[columnIndex].up();
        if (columnHeight > maxHeight)
            maxHeight = columnHeight;
    }
    return maxHeight;
}

bool Board::hasAnyFoundationCards() const {
    for (size_t foundationIndex = 0;
         foundationIndex < foundation.size(); ++foundationIndex) {
        if (foundation[foundationIndex].up() > 0)
            return true;
    }
    return false;
}

void Board::printFoundationSection(ostream& out) const {
    // Summarize how many completed suits we have of each suit.
    int completedPerSuit[Card::MAXSUIT] = {0};
    for (size_t foundationIndex = 0;
         foundationIndex < foundation.size(); ++foundationIndex) {
        const Pile& fPile = foundation[foundationIndex];
        if (fPile.up() == 0)
            continue;
        // All cards in a completed suit pile share the same suit, so
        // we can inspect the first visible card.
        const Card& firstCard = fPile.face(0);
        int suitIndex = firstCard.suitIndex();
        if (suitIndex >= 0 && suitIndex < Card::MAXSUIT) {
            ++completedPerSuit[suitIndex];
        }
    }

    out << "Completed suits: ";
    for (int suitIndex = 0; suitIndex < Card::MAXSUIT; ++suitIndex) {
        out << Card::suitLetter[suitIndex] << ':'
            << completedPerSuit[suitIndex];
        if (suitIndex + 1 < Card::MAXSUIT)
            out << ' ';
    }
    out << '\n';

    // Then print each completed suit pile as before.
    for (size_t foundationIndex = 0;
         foundationIndex < foundation.size(); ++foundationIndex) {
        const Pile& fPile = foundation[foundationIndex];
        if (fPile.up() == 0)
            continue;
        for (int cardIndex = 0; cardIndex < fPile.up(); ++cardIndex) {
            out << fPile.face(cardIndex).shortName();
            if (cardIndex + 1 < fPile.up())
                out << ' ';
        }
        out << '\n';
    }
}

void Board::printTableauHeader(ostream& out) const {
    for (int columnIndex = 0; columnIndex < Board::PILES_PER_TABLEAU;
         ++columnIndex) {
        out << (columnIndex + 1);
        if (columnIndex + 1 < Board::PILES_PER_TABLEAU)
            out << "  ";
    }
    out << '\n';
}

void Board::printTableauRows(ostream& out, int maxHeight) const {
    for (int rowIndex = 0; rowIndex < maxHeight; ++rowIndex) {
        for (int columnIndex = 0;
             columnIndex < Board::PILES_PER_TABLEAU; ++columnIndex) {
            const int hiddenCount = tableau[columnIndex].down();
            if (rowIndex < hiddenCount) {
                out << "--";
            } else {
                const int visibleIndex = rowIndex - hiddenCount;
                if (visibleIndex >= 0 &&
                    visibleIndex < tableau[columnIndex].up()) {
                    out << tableau[columnIndex]
                               .face(visibleIndex)
                               .shortName();
                } else {
                    out << "  ";
                }
            }
            if (columnIndex + 1 < Board::PILES_PER_TABLEAU)
                out << ' ';
        }
        out << '\n';
    }
}