//
// Card.cpp
// Spider-board
//
// Created by Michael Fischer on 9/11/25.
// Updated by Ian Tinney on 10/3/25.
// Updated again by Ian Tinney on 10/23/25 for PA-2.
// Updated by Ian Tinney on 10/31/25 for PA-3.
// Updated by Ian Tinney on 10/31/25 for PA-4.
// Unchanged for PA-5.
//
// --------------------------------------------------------------

#include "Card.hpp"

// static tables
const string Card::spotLetter = "A23456789TJQK";
const string Card::suitLetter = "SHDC";
const array<string, Card::MAXSPOT> Card::spotLbl = {
    "Ace", "2", "3",  "4",    "5",     "6",   "7",
    "8",   "9", "10", "Jack", "Queen", "King"};
const array<string, Card::MAXSUIT> Card::suitLbl = {
    "spades", "hearts", "diamonds", "clubs"};

// --------------------------------------------------------------
string Card::shortName() const {
    // construct and return a string on the fly
    return string{spotLetter.at(spot), suitLetter.at(suit)};
}

string Card::longName() const {
    // return string from operator+()
    return spotLbl.at(spot) + " of " + suitLbl.at(suit);
}

// --------------------------------------------------------------
ostream& Card::print(ostream& sout) const {
    // print long form and newline
    return sout << longName();
}

int Card::spotIndex() const noexcept { return spot; }

int Card::suitIndex() const noexcept { return suit; }
