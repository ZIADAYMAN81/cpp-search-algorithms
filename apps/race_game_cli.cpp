// Play Red against the solver-driven Green AI: ./race_game
// Enter "row col" (1-based) of the Red token to move right, or "pass".
#include <iostream>
#include <string>

#include "race_game.hpp"

using race::Player;

int main() {
    race::State state = race::standardStart();
    race::Solver solver;
    std::cout << "Red (you) moves right, Green (AI) moves down. First to get three tokens across wins.\n";
    while (true) {
        std::cout << '\n' << race::render(state);
        if (race::hasWon(state, Player::Red)) { std::cout << "Red wins!\n"; break; }
        if (race::hasWon(state, Player::Green)) { std::cout << "Green wins!\n"; break; }
        auto options = race::moves(state);
        if (options.empty()) {
            std::cout << (state.toMove == Player::Red ? "Red" : "Green") << " has no legal move and loses.\n";
            break;
        }
        if (state.toMove == Player::Red) {
            std::cout << "Your move (row col, or 'pass'): ";
            std::string a;
            if (!(std::cin >> a)) return 0;
            if (a == "pass") { state.toMove = Player::Green; continue; }
            int col = 0;
            std::cin >> col;
            const int row = std::atoi(a.c_str()) - 1;
            --col;
            const int n = static_cast<int>(state.board.size());
            if (row < 0 || row >= n || col < 0 || col + 1 >= n || state.board[row][col] != 'R' ||
                state.board[row][col + 1] != '.') {
                std::cout << "Invalid move, try again.\n";
                continue;
            }
            state.board[row][col] = '.';
            state.board[row][col + 1] = 'R';
            state.toMove = Player::Green;
        } else {
            const bool winning = solver.wins(state);
            state = solver.bestMove(state);
            std::cout << "Green moves" << (winning ? " (forced win)" : "") << ".\n";
        }
    }
    std::cout << "Positions solved: " << solver.positionsSolved() << '\n';
    return 0;
}
