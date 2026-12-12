#pragma once

#include "Macros.hpp"
#include "bot/BitBoards.hpp"
#include <ostream>

enum class Side : bool {
    RED,
    YELLOW
};

class Board {
public:
    // probably make these members variables private later
    BitBoard red = 0;
    BitBoard yellow = 0;

    // constructors to make initial bitboard state with various board encodings
    FN_CI Board(BitBoard red, BitBoard yellow) : red(red), yellow(yellow) {}

    FN_NC bool contains_bitboard_collisions() const;
};

// not a particularily big deal whether this is a const ref or copy of Board
std::ostream &operator<<(std::ostream &stream, Board board);
