//
// Card.hpp
// Spider-board
//
// Updated by Ian Tinney on 10/23/25
// Updated by Ian Tinney on 10/31/25 for PA-3.
// Updated by Ian Tinney on 11/29/25 for PA-4.
// Unchanged for PA-5.
//

#ifndef Card_hpp
#define Card_hpp

#include "tools.hpp"

// Card: one playing card, 0-based indexing (spot 0..12, suit 0..3)
class Card {
public:
    static const int MAXSPOT = 13;
    static const int MAXSUIT = 4;

    // Does not allow the possibility of bad spot or suit
    Card() : spot(0), suit(0) {}
    Card(int spt, int sut) : spot(spt), suit(sut) {
        if (spot < 0 || spot >= MAXSPOT || suit < 0 ||
            suit >= MAXSUIT) {
            fatal("Card indices out of range");
        }
    }

    string shortName() const;
    string longName() const;
    ostream& print(ostream& out) const;

    // name tables live here
    static const string spotLetter;
    static const string suitLetter;
    static const array<string, MAXSPOT> spotLbl;
    static const array<string, MAXSUIT> suitLbl;

    // Simple observers used by Spider/Board rules
    int spotIndex() const noexcept;
    int suitIndex() const noexcept;

private:
    int spot; // 0..12
    int suit; // 0..3
};

inline ostream& operator<<(ostream& out, const Card& cd) {
    return cd.print(out);
}
#endif /* Card_hpp */
