//
// Board.hpp
// Spider-board
//
// Created by Ian Tinney on 10/23/25
// Updated by Ian Tinney on 10/31/25 for PA-3.
// Updated by Ian Tinney on 11/29/25 for PA-4.
// Updated by Ian Tinney on 11/30/25 for PA-5.
//

#ifndef Board_hpp
#define Board_hpp

#include "Deck.hpp"
#include "Pile.hpp"
#include "tools.hpp"

class Board {
public:
    static constexpr int PILES_PER_TABLEAU = 10; // used in print
private:
    Deck stock; // copy of initial shuffled deck used for dealing
public:
    explicit Board(
        Deck& src); // copies src into stock and deals initial tableau

    void print(ostream& out) const;
    // Exposes an alias for script compatibility (PA-3 ex uses
    // bd.stk[i]).
    Pile (&stk)[PILES_PER_TABLEAU];

    // Operations for PA3
    void moveCards(int cardCountToMove, Pile& sourcePile,
                   Pile& destinationPile);
    void dealRow();
    void revealCard(Pile& targetPile);
    void removeFullSuit(Pile& targetPile);
    bool isWon() const;

    // PA-5: undo support
    void undoLastAction();

private:

    // Types used to record primitive changes for undo support.
    enum class PrimitiveOpKind {
        MoveRun,
        DealCardToColumn,
        RevealTopCard,
        MoveSuitToFoundation
    };

    struct PrimitiveOp {
        PrimitiveOpKind kind;
        int srcCol;    // tableau column index for the source pile
        int dstCol;    // tableau column index for the destination (if any)
        int cardCount; // number of cards affected (1 for flips/deals)
    };

    struct UndoFrame {
        vector<PrimitiveOp> operations;
    };

    vector<UndoFrame> undoStack;

    Pile tableau[PILES_PER_TABLEAU];
    vector<Pile> foundation;

    // Printing helpers:
    int computeMaxHeight() const;
    bool hasAnyFoundationCards() const;
    void printFoundationSection(ostream& out) const;
    void printTableauHeader(ostream& out) const;
    void printTableauRows(ostream& out, int maxHeight) const;

    // Automatic Spider maintenance after moves/deals
    void applyAutomaticActions();

    void applyAutomaticActions(UndoFrame& frame);

    int tableauIndexFor(const Pile& pile) const;
    void undoPrimitive(const PrimitiveOp& op);
};

#endif /* Board_hpp */