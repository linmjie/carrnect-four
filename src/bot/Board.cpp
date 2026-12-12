#include "bot/Board.hpp"
#include "Macros.hpp"
#include "bot/BitBoards.hpp"
#include <string_view>

FN_NC bool Board::contains_bitboard_collisions() const {
    return BB::clean(red) & BB::clean(yellow);
}

static constexpr std::string_view RED = "\033[1;31m";
static constexpr std::string_view YELLOW = "\033[1;33m";
static constexpr std::string_view RESET = "\033[0m";

std::ostream &operator<<(std::ostream &stream, Board board) {
    for (int i = 0; i < BB::SIZE; ++i) {
        if (BB::is_bit_present(board.red, i)) {
            stream << RED << 'X' << RESET;
        } else if (BB::is_bit_present(board.yellow, i)) {
            stream << YELLOW << 'O' << RESET;
        } else {
            stream << '_';
        }

        if (i != 0 && i % 7 == 0) {
            stream << '\n';
        }
    }

    return stream;
}
