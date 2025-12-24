//
// Deck.cpp
// Spider-board
//
// Created by Ian Tinney on 9/29/25.
// Modified by Ian Tinney on 10/23/25.
// Updated by Ian Tinney on 10/31/25 for PA-3.
// Updated by Ian Tinney on 11/29/25 for PA-4.
// Updated by Ian Tinney on 11/30/25 for PA-5.
//

#include "Deck.hpp"

Deck::Deck() {
    int idx = 0;
    for (int copy = 0; copy < 2; ++copy) {
        for (int suit = 0; suit < Card::MAXSUIT; ++suit) {
            for (int spot = 0; spot < Card::MAXSPOT; ++spot) {
                cards[idx++] = Card{spot, suit};
            }
        }
    }
}

void Deck::shuffle() {
    // Fisher-Yates / Knuth shuffle
    for (int crd = DECK_SIZE; crd > 1; --crd) {
        int r = rand() % crd;
        swap(cards[r], cards[crd - 1]);
    }
    nextIndex = 0; // resetting nextIndex after shuffling
}

void Deck::print(ostream& out) const {
    // Prints a deck
    for (int cardIdx = 0; cardIdx < DECK_SIZE; ++cardIdx) {
        out << cards[cardIdx].shortName();
        if ((cardIdx + 1) % CARDS_PER_LINE == 0) {
            out << '\n';
        } else {
            out << ' ';
        }
    }
}

Card Deck::deal() {
    if (nextIndex >= DECK_SIZE) {
        fatal("Deck::deal: empty");
    }
    return cards[nextIndex++];
}

void Deck::putBackOnTop(const Card& card) {
    if (nextIndex <= 0) {
        fatal("Deck::putBackOnTop: cannot put card back onto full deck");
    }
    --nextIndex;
    cards[nextIndex] = card;
}

int Deck::remaining() const { return DECK_SIZE - nextIndex; }