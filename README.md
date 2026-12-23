# Search Algorithms in C++: N-Queens Recommender and Game-Tree Solver

[![tests](https://github.com/ZIADAYMAN81/cpp-search-algorithms/actions/workflows/tests.yml/badge.svg)](https://github.com/ZIADAYMAN81/cpp-search-algorithms/actions/workflows/tests.yml)

> Analysis of Algorithms coursework, The British University in Egypt, 2025. Author: Ziad Ayman.

Two classic search problems solved **without recursion**, using explicit stacks, in modern C++17, with a CMake build, command-line apps and a self-contained test suite.

![A chessboard with the recommended next queen, and four positions from a race game the solver wins for Red](docs/boards.png)

## 1. N-Queens move recommender
Given an N × N board with some queens already placed, recommend the **next queen to place** so that the position can still be completed, or report that no solution is reachable.

```text
$ ./nqueens 8 5,3 8,7          # queens already at row 5 col 3 and row 8 col 7
Recommended next move: row 1, column 5
```

- **Iterative backtracking** with an explicit stack of (row, next column) frames; pre-placed queens stay fixed **in any row**.
- **Input validation:** detects pre-placed queens that already attack each other.
- **Solution counting** with bitmasks (columns and both diagonals as bit sets), verified against the known counts for N = 1…12 (1, 0, 0, 2, 10, 4, 40, 92, 352, 724, 2,680, 14,200).

## 2. Game-tree solver for a two-player race game
Red tokens move right and Green tokens move down; the first player to get three tokens across the board wins, and a player with no legal move loses. The solver decides whether a position is a **forced win** and plays the best move.

- **Iterative depth-first search** with an explicit stack: each frame keeps its generated moves and the index of the next one to explore, so results propagate up the stack without recursion.
- **Transposition table** (hash map of solved positions) so each position is solved only once.
- **Verified** against a plain recursive reference on all **2,053 reachable positions** of the standard 5 × 5 game. The starting position is a forced win for the first player.
- An interactive command-line game where you play Red against the solver.

## Build and test
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/tests          # 36 checks
./build/nqueens 8 1,1
./build/race_game
```
Builds warning-free with MSVC `/W4` and with GCC or Clang `-Wall -Wextra -Wpedantic`.

## Project structure
```
include/   nqueens.hpp, race_game.hpp     # public interfaces
src/       nqueens.cpp, race_game.cpp     # algorithms
apps/      nqueens_cli.cpp, race_game_cli.cpp
tests/     tests.cpp                      # framework-free test runner
```

## What changed from the original coursework code
- The N-Queens solver assumed pre-placed queens were in the top rows and could overwrite a queen placed lower down. It now treats every pre-placed queen as fixed, validates them, and recommends a single next move.
- The game solver was split into reusable rules and search code, gained a transposition table, and is now checked against an independent recursive implementation.

## Tech stack
C++17 · STL (stack, unordered_map, optional) · CMake · MSVC / GCC / Clang

## License
MIT, see [LICENSE](LICENSE).
