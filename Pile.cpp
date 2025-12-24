//
// Pile.cpp
// Spider-board
//
// Created by Ian Tinney on 10/21/25.
// Updated by Ian Tinney on 10/31/25 for PA-3.
// Updated by Ian Tinney on 11/29/25 for PA-4.
// Updated by Ian Tinney on 11/30/25 for PA-5.
//
// --------------------------------------------------------------

#include "Pile.hpp"

void Pile::pushDown(const Card& hiddenCard) {
    downCards.push_back(hiddenCard);
}

void Pile::pushUp(const Card& visibleCard) {
    upCards.push_back(visibleCard);
}

int Pile::down() const noexcept { return int(downCards.size()); }
int Pile::up() const noexcept { return int(upCards.size()); }

const Card& Pile::face(int visibleIndex) const {
    if (visibleIndex < 0 || visibleIndex >= int(upCards.size())) {
        throw GameError("Pile::face: index out of range");
    }
    return upCards[visibleIndex];
}

void Pile::revealOne() {
    if (downCards.empty()) {
        throw GameError("Pile::revealOne: empty");
    }
    // Move the last hidden card to visible stack.
    Card topHidden = downCards.back();
    downCards.pop_back();
    upCards.push_back(topHidden);
}

void Pile::hideOne() {
    if (upCards.empty()) {
        throw GameError("Pile::hideOne: no visible cards to hide");
    }
    Card topVisible = upCards.back();
    upCards.pop_back();
    downCards.push_back(topVisible);
}

bool Pile::hasTopRun(int runLength, Card& bottomCardOut) const {
    // A non-positive length or a length exceeding the number of visible
    // cards cannot form a run. We treat this as "no run" rather than
    // throwing, since Board is responsible for parameter validation.
    int visibleCount = up();
    if (runLength <= 0 || runLength > visibleCount) {
        return false;
    }

    // Top runLength cards live in upCards[visibleCount - runLength ..
    // visibleCount-1]
    int startIndex = visibleCount - runLength;

    const Card& firstCard = upCards[startIndex];
    int requiredSuit = firstCard.suitIndex();

    // A sequence is consecutive if each card has spot value one less
    // than its predecessor when read left-to-right from the bottom of
    // the stack. That is, for indices i = startIndex+1 ..
    // visibleCount-1:
    //   spot(i) == spot(i-1) - 1
    for (int index = startIndex + 1; index < visibleCount; ++index) {
        const Card& prevCard = upCards[index - 1];
        const Card& currentCard = upCards[index];

        if (currentCard.suitIndex() != requiredSuit) {
            return false;
        }
        if (currentCard.spotIndex() != prevCard.spotIndex() - 1) {
            return false;
        }
    }

    // If we reach this point, the top runLength visible cards form a
    // run.
    bottomCardOut = firstCard; // leftmost (bottom) card of the run
    return true;
}

bool Pile::canAcceptRun(const Card& bottomCard) const {
    // Completely empty pile always accepts.
    if (downCards.empty() && upCards.empty()) {
        return true;
    }

    // If there are hidden cards but no visible card, the pile does not
    // present a legal destination top; under Board's invariants this
    // should not occur, so we conservatively reject.
    if (upCards.empty()) {
        return false;
    }

    const Card& topCard = upCards.back();
    int topSpot = topCard.spotIndex();
    int bottomSpot = bottomCard.spotIndex();

    // Legal if the destination's top visible card has spot value one
    // greater than the leftmost card of the run.
    return topSpot == bottomSpot + 1;
}

void Pile::moveTopVisiblesTo(Pile& dst, int visibleCount) {
    if (visibleCount <= 0) {
        throw GameError(
            "Pile::moveTopVisiblesTo: count must be positive");
    }
    if (int(upCards.size()) < visibleCount) {
        throw GameError("Pile::moveTopKTo: insufficient visible cards");
    }
    // Preserve order: copy into a small buffer, then append to
    // destination.
    vector<Card> buffer;
    buffer.reserve(visibleCount);
    int startIndex = int(upCards.size()) - visibleCount;
    for (int bufferIndex = 0; bufferIndex < visibleCount;
         ++bufferIndex) {
        buffer.push_back(upCards[startIndex + bufferIndex]);
    }
    // Removes from source
    for (int popIndex = 0; popIndex < visibleCount; ++popIndex) {
        upCards.pop_back();
    }
    // Appends to destination
    for (int appendIndex = 0; appendIndex < visibleCount;
         ++appendIndex) {
        dst.pushUp(buffer[appendIndex]);
    }
}


Card Pile::popTopVisible() {
    if (upCards.empty()) {
        throw GameError("Pile::popTopVisible: no visible cards");
    }
    Card topVisible = upCards.back();
    upCards.pop_back();
    return topVisible;
}