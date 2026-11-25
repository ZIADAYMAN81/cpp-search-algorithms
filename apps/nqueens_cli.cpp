// Usage: nqueens <n> [row,col ...]   (1-based positions of queens already on the board)
// Example: nqueens 8 1,1 5,3
#include <cstdlib>
#include <iostream>
#include <string>

#include "nqueens.hpp"

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "usage: nqueens <n> [row,col ...]\n";
        return 2;
    }
    const int n = std::atoi(argv[1]);
    if (n < 1 || n > 30) {
        std::cerr << "n must be between 1 and 30\n";
        return 2;
    }
    nq::Board board(n, -1);
    for (int i = 2; i < argc; ++i) {
        const std::string arg = argv[i];
        const auto comma = arg.find(',');
        if (comma == std::string::npos) { std::cerr << "bad position: " << arg << '\n'; return 2; }
        const int r = std::atoi(arg.substr(0, comma).c_str()) - 1, c = std::atoi(arg.substr(comma + 1).c_str()) - 1;
        if (r < 0 || r >= n || c < 0 || c >= n || board[r] >= 0) { std::cerr << "invalid position: " << arg << '\n'; return 2; }
        board[r] = c;
    }
    std::cout << "Current board:\n" << nq::render(board);
    if (!nq::isConsistent(board)) {
        std::cout << "\nThe queens already placed attack each other.\n";
        return 1;
    }
    if (auto move = nq::recommendNextMove(board)) {
        std::cout << "\nRecommended next move: row " << move->row + 1 << ", column " << move->col + 1 << '\n';
        std::cout << "\nOne full solution from here:\n" << nq::render(*nq::complete(board));
    } else {
        std::cout << "\nNo solution can be reached from this position.\n";
    }
    return 0;
}
