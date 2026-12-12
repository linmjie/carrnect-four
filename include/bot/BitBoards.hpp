#pragma once

#include "Macros.hpp"

#include <cstdint>

/**
 * @brief An optimized binary representation of the board
 *
 * Rather than representing a board as either a 2d array or a flattened 1d
 * array, we can represent the board as a number of bitboards. A board's grid is
 * flattened into a single row to make it 1d. A point would therefore be (x * y)
 * instead of (y, x). In a bitboard, the board is just a bitfield/integer where
 * each bit in the bitboard corresponds to the presence of a piece (which is why
 * the board is flattened: a bitboard is just a string of bits and can't be a
 * grid). Each bit is either a 0 if no piece is present or 1 if a piece is
 * present. Because bitboards only encode the presence of a piece, there must be
 * one bitboard for each sided piece. Connect Four only has one piece, so there
 * is one bitboard for red pieces and another bitboard for yellow pieces.
 * Because bitboards are just integers, they take advantage of incredibly fast
 * bitwise operations to make certain tasks significantly faster than equivelant
 * array-like implementations.
 *
 * Here are some common operations:
 * | (or operator): concatenates boards -- union
 * & (and operator): makes board of overlap -- intersection
 * ^ (xor operator): concatenates but removes overlap -- symmetric difference
 * (board >> pos) & 1: selects a single bit at index `pos` (starts at 0)
 *
 * Bitboards are also more memory efficient for Connect Four, needing only 16
 * bytes (12 if compacted) where an array-grid implementation would use 42 bytes
 *
 * @note Considering using std::bitset<42> instead
 */
using BitBoard = uint64_t;

namespace BB {

constexpr int SIZE = 42;
constexpr BitBoard FULL_BOARD = 0x3ffffffffff;

FN_NCI bool is_bit_present(BitBoard b, int pos) { return (b >> pos) & 1; }

/**
 * @brief Clears the "outer" bits of the bitboard outside of the 42 bit field
 *
 * A bitboard is just a 64-bit number, but only 42 bits are needed. Bitshift
 * rights >= 42 should first clean the bitboard to prevent the outer bits
 * interferring with expected behavior. Anything that acts on the entire
 * bitboard should also clear the bitboard for the same reason.
 */
FN_NCI BitBoard clean(BitBoard b) { return b & FULL_BOARD; }

} // namespace BB
