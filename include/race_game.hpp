// Two-player "race" game solved by game-tree search.
//
// Rules (5 x 5 board by default): Red tokens move one square right, Green tokens one square down,
// only into empty squares. A player wins when three of their tokens reach the far edge
// (Red: last column, Green: last row). A player with no legal move loses.
#pragma once

#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

namespace race {

enum class Player : std::uint8_t { Red, Green };

inline Player opponent(Player p) { return p == Player::Red ? Player::Green : Player::Red; }

struct State {
    std::vector<std::string> board;  // rows of '.', 'R' and 'G'
    Player toMove = Player::Red;
    bool operator==(const State& o) const { return board == o.board && toMove == o.toMove; }
};

struct StateHash {
    std::size_t operator()(const State& s) const;
};

State standardStart();
bool hasWon(const State& s, Player p);
std::vector<State> moves(const State& s);  // every legal successor for the player to move

// Is the position a win for the player to move?
bool winsRecursive(const State& s);  // reference implementation (plain recursion)

class Solver {
public:
    // Iterative depth-first search with an explicit stack and a transposition table.
    bool wins(const State& s);
    // A winning move if one exists, otherwise any legal move (or the same state when stuck).
    State bestMove(const State& s);
    std::size_t positionsSolved() const { return memo_.size(); }

private:
    std::unordered_map<State, bool, StateHash> memo_;
};

std::string render(const State& s);

}  // namespace race
