#include "race_game.hpp"

#include <functional>
#include <sstream>
#include <stack>
#include <utility>

namespace race {

std::size_t StateHash::operator()(const State& s) const {
    std::size_t h = static_cast<std::size_t>(s.toMove);
    for (const auto& row : s.board) h = h * 1315423911u ^ std::hash<std::string>{}(row);
    return h;
}

State standardStart() {
    return State{{".GGG.", "R....", "R....", "R....", "....."}, Player::Red};
}

bool hasWon(const State& s, Player p) {
    const int n = static_cast<int>(s.board.size());
    int count = 0;
    for (int i = 0; i < n; ++i) {
        if (p == Player::Red && s.board[i][n - 1] == 'R') ++count;
        if (p == Player::Green && s.board[n - 1][i] == 'G') ++count;
    }
    return count >= 3;
}

std::vector<State> moves(const State& s) {
    std::vector<State> out;
    const int n = static_cast<int>(s.board.size());
    const char me = s.toMove == Player::Red ? 'R' : 'G';
    for (int r = 0; r < n; ++r) {
        for (int c = 0; c < n; ++c) {
            if (s.board[r][c] != me) continue;
            const int nr = me == 'G' ? r + 1 : r, nc = me == 'R' ? c + 1 : c;
            if (nr < n && nc < n && s.board[nr][nc] == '.') {
                State next = s;
                next.board[r][c] = '.';
                next.board[nr][nc] = me;
                next.toMove = opponent(s.toMove);
                out.push_back(std::move(next));
            }
        }
    }
    return out;
}

bool winsRecursive(const State& s) {
    if (hasWon(s, s.toMove)) return true;
    if (hasWon(s, opponent(s.toMove))) return false;
    for (const State& next : moves(s))
        if (!winsRecursive(next)) return true;  // a move that leaves the opponent lost
    return false;                               // no moves, or every move lets the opponent win
}

bool Solver::wins(const State& root) {
    struct Frame {
        explicit Frame(State s) : state(std::move(s)) {}
        State state;
        std::vector<State> children;
        std::size_t next = 0;
        bool expanded = false;
    };
    std::stack<Frame> st;
    st.emplace(root);
    bool lastResult = false;
    bool haveResult = false;

    while (!st.empty()) {
        Frame& f = st.top();
        if (haveResult) {  // a child just finished
            haveResult = false;
            if (!lastResult) {  // child (opponent to move) loses -> we win
                memo_[f.state] = true;
                lastResult = true;
                haveResult = true;
                st.pop();
                continue;
            }
        }
        if (!f.expanded) {
            if (auto it = memo_.find(f.state); it != memo_.end()) {
                lastResult = it->second; haveResult = true; st.pop(); continue;
            }
            if (hasWon(f.state, f.state.toMove) || hasWon(f.state, opponent(f.state.toMove))) {
                lastResult = hasWon(f.state, f.state.toMove);
                memo_[f.state] = lastResult; haveResult = true; st.pop(); continue;
            }
            f.children = moves(f.state);
            f.expanded = true;
        }
        if (f.next == f.children.size()) {  // all children explored, none was losing
            memo_[f.state] = false;
            lastResult = false; haveResult = true; st.pop(); continue;
        }
        State child = f.children[f.next++];
        st.emplace(std::move(child));
    }
    return lastResult;
}

State Solver::bestMove(const State& s) {
    auto options = moves(s);
    for (const State& next : options)
        if (!wins(next)) return next;
    return options.empty() ? s : options.front();
}

std::string render(const State& s) {
    std::ostringstream out;
    for (const auto& row : s.board) {
        for (char c : row) out << ' ' << c;
        out << '\n';
    }
    return out.str();
}

}  // namespace race
