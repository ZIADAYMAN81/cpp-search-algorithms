// N-Queens move recommender: iterative (stack-based) backtracking that respects queens already on the board.
#pragma once

#include <optional>
#include <string>
#include <vector>

namespace nq {

// queens[row] = column (0-based) or -1 when the row is empty.
using Board = std::vector<int>;

struct Move {
    int row;
    int col;
};

// True when no two queens on the board attack each other.
bool isConsistent(const Board& board);

// Completes the board, keeping every pre-placed queen fixed. Uses an explicit stack, no recursion.
std::optional<Board> complete(const Board& board);

// The next queen to place (in the first empty row) that still leads to a full solution.
std::optional<Move> recommendNextMove(const Board& board);

// Number of complete solutions for an empty n x n board (iterative backtracking with bitmasks).
long long countSolutions(int n);

std::string render(const Board& board);

}  // namespace nq
