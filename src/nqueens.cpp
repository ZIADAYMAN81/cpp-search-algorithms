#include "nqueens.hpp"

#include <cstdlib>
#include <sstream>
#include <stack>

namespace nq {

namespace {

bool attacks(int r1, int c1, int r2, int c2) {
    return c1 == c2 || std::abs(r1 - r2) == std::abs(c1 - c2);
}

// Can a queen go at (row, col) given every queen currently on the board (fixed or placed)?
bool safe(const Board& board, int row, int col) {
    for (int r = 0; r < static_cast<int>(board.size()); ++r) {
        if (r != row && board[r] >= 0 && attacks(r, board[r], row, col)) return false;
    }
    return true;
}

}  // namespace

bool isConsistent(const Board& board) {
    const int n = static_cast<int>(board.size());
    for (int r = 0; r < n; ++r) {
        if (board[r] < -1 || board[r] >= n) return false;
        if (board[r] >= 0 && !safe(board, r, board[r])) return false;
    }
    return true;
}

std::optional<Board> complete(const Board& start) {
    if (!isConsistent(start)) return std::nullopt;
    const int n = static_cast<int>(start.size());
    std::vector<int> freeRows;
    for (int r = 0; r < n; ++r)
        if (start[r] < 0) freeRows.push_back(r);

    Board board = start;
    // Each stack frame is the index into freeRows and the next column to try in that row.
    std::stack<std::pair<std::size_t, int>> frames;
    frames.push({0, 0});
    while (!frames.empty()) {
        auto& [idx, nextCol] = frames.top();
        if (idx == freeRows.size()) return board;  // every empty row has a queen
        const int row = freeRows[idx];
        board[row] = -1;
        bool placed = false;
        for (int col = nextCol; col < n; ++col) {
            if (safe(board, row, col)) {
                board[row] = col;
                nextCol = col + 1;  // resume here if we backtrack into this frame
                frames.push({idx + 1, 0});
                placed = true;
                break;
            }
        }
        if (!placed) frames.pop();  // dead end: backtrack
    }
    return std::nullopt;
}

std::optional<Move> recommendNextMove(const Board& board) {
    int row = -1;
    for (int r = 0; r < static_cast<int>(board.size()); ++r)
        if (board[r] < 0) { row = r; break; }
    if (row < 0) return std::nullopt;  // board already full
    auto solved = complete(board);
    if (!solved) return std::nullopt;
    return Move{row, (*solved)[row]};
}

long long countSolutions(int n) {
    if (n <= 0) return 0;
    const unsigned all = (1u << n) - 1;
    long long count = 0;
    // frame: columns, left diagonals, right diagonals, remaining candidate positions
    struct Frame { unsigned cols, ld, rd, avail; };
    std::stack<Frame> st;
    st.push({0, 0, 0, all});
    while (!st.empty()) {
        Frame& f = st.top();
        if (f.cols == all) { ++count; st.pop(); continue; }
        if (!f.avail) { st.pop(); continue; }
        const unsigned bit = f.avail & (~f.avail + 1);  // lowest available square
        f.avail ^= bit;
        const unsigned cols = f.cols | bit, ld = ((f.ld | bit) << 1) & all, rd = (f.rd | bit) >> 1;
        st.push({cols, ld, rd, all & ~(cols | ld | rd)});
    }
    return count;
}

std::string render(const Board& board) {
    std::ostringstream out;
    for (int r = 0; r < static_cast<int>(board.size()); ++r) {
        for (int c = 0; c < static_cast<int>(board.size()); ++c) out << (board[r] == c ? " Q" : " .");
        out << '\n';
    }
    return out.str();
}

}  // namespace nq
