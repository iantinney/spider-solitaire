//
// main.cpp
// Spider solitaire interactive driver
//
// Programming Assignment 4
// Written by Ian Tinney on 11/29/25.
// Updated by Ian Tinney on 11/30/25 for PA-5.
//

#include "Spider.hpp"
#include "tools.hpp"

// --------------------------- main ------------------------------------
int main(int argc, const char* argv[]) {
    banner();

    if (argc < 2) {
        fatal("usage: spider <seed>");
    }

    long seed = strtol(argv[1], nullptr, 10);
    cout << "Using seed = " << seed << '\n';
    srand((unsigned)seed);

    Spider game(seed);
    game.play();

    bye();
    return 0;
}
