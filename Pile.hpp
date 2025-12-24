//
// Pile.hpp
// Spider-board
//
// Created by Ian Tinney on 10/23/25
// Updated by Ian Tinney on 10/31/25
// Updated by Ian Tinney on 10/31/25 for PA-3.
// Updated by Ian Tinney on 11/29/25 for PA-4
// Updated by Ian Tinney on 11/30/25 for PA-5.
//
#ifndef Pile_hpp
#define Pile_hpp

#include "Card.hpp"
#include "tools.hpp"

class Pile {
public:
    Pile() = default;

    // Mutators used during the initial deal (and later moves)

    void pushDown(
        const Card& hiddenCard); // store a hidden card (top at back)
    void pushUp(
        const Card& visibleCard); // push one visible card (top at back)

    // PA-3 helpers used by Board operations
    void revealOne();
    void moveTopVisiblesTo(Pile& dst, int visibleCount);

    // PA-5 helpers used by Board for undo support
    void hideOne();
    Card popTopVisible();

    // Observers
    int down() const noexcept; // number of hidden cards
    int up() const noexcept;   // number of visible cards
    const Card& face(int visibleIndex)
        const; // nth visible (0-based from first face-up)

    // Spider helpers used by Board for move legality
    bool hasTopRun(int runLength, Card& bottomCardOut) const;
    bool canAcceptRun(const Card& bottomCard) const;

private:
    vector<Card> downCards;
    vector<Card> upCards; // visible cards, top at back
};

#endif /* Pile_hpp */