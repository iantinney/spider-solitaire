//
// Deck.hpp
// Spider-board
//
// Created by Ian Tinney on 9/29/25.
// Modified by Ian Tinney on 10/23/25
// Updated by Ian Tinney on 10/31/25 for PA-3.
// Updated by Ian Tinney on 11/29/25 for PA-4.
// Updated by Ian Tinney on 11/30/25 for PA-5.
//
#ifndef Deck_hpp
#define Deck_hpp
#include "Card.hpp"
#include "tools.hpp"

class Deck {
public:
    static constexpr int DECK_SIZE = 104;
    static constexpr int CARDS_PER_LINE = 13;

    // Creates two ordered decks (2 × 52)
    Deck();
    // Inplace shuffle
    void shuffle();
    // Prints 13 cards per line using shortName()
    void print(ostream& out) const;
    // Deal function for pset2
    Card deal();
    int remaining() const;

    // Allows Board to restore cards to the top of the stock when undoing
    // a deal. Must be called in strict LIFO order with respect to deal().
    void putBackOnTop(const Card& card);


private:
    Card cards[DECK_SIZE];
    int nextIndex = 0;
};

#endif /* Deck_hpp */