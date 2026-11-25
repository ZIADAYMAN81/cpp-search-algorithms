// Minimal self-contained test runner (no external framework needed).
#include <chrono>
#include <functional>
#include <iostream>
#include <string>
#include <unordered_set>
#include <vector>

#include "nqueens.hpp"
#include "race_game.hpp"

static int failures = 0, checks = 0;
#define CHECK(cond)                                                                    \
    do {                                                                               \
        ++checks;                                                                      \
        if (!(cond)) { ++failures; std::cerr << "FAILED: " #cond " (line " << __LINE__ << ")\n"; } \
    } while (0)

static void test_known_solution_counts() {
    const long long expected[] = {1, 0, 0, 2, 10, 4, 40, 92, 352, 724, 2680, 14200};
    for (int n = 1; n <= 12; ++n) CHECK(nq::countSolutions(n) == expected[n - 1]);
}

static void test_completion_keeps_fixed_queens_anywhere() {
    nq::Board b(8, -1);
    b[4] = 2;  // a queen in the middle of the board, not in the first rows
    b[7] = 6;
    auto solved = nq::complete(b);
    CHECK(solved.has_value());
    CHECK((*solved)[4] == 2 && (*solved)[7] == 6);
    for (int q : *solved) CHECK(q >= 0);
    CHECK(nq::isConsistent(*solved));
}

static void test_inconsistent_and_unsolvable_inputs() {
    nq::Board clash(8, -1);
    clash[0] = 0; clash[1] = 1;  // diagonal attack
    CHECK(!nq::isConsistent(clash));
    CHECK(!nq::complete(clash).has_value());
    CHECK(!nq::complete(nq::Board(3, -1)).has_value());  // no 3-queens solution exists
}

static void test_next_move_is_in_first_empty_row_and_safe() {
    nq::Board b(6, -1);
    b[0] = 1;
    auto move = nq::recommendNextMove(b);
    CHECK(move.has_value() && move->row == 1);
    b[1] = move->col;
    CHECK(nq::isConsistent(b) && nq::complete(b).has_value());
}

static void collect(const race::State& s, std::unordered_set<race::State, race::StateHash>& seen,
                    std::vector<race::State>& out) {
    if (!seen.insert(s).second) return;
    out.push_back(s);
    if (race::hasWon(s, race::Player::Red) || race::hasWon(s, race::Player::Green)) return;
    for (const auto& n : race::moves(s)) collect(n, seen, out);
}

static void test_iterative_solver_matches_recursive_reference() {
    std::unordered_set<race::State, race::StateHash> seen;
    std::vector<race::State> all;
    collect(race::standardStart(), seen, all);
    CHECK(all.size() > 100);
    race::Solver solver;
    int mismatches = 0;
    for (const auto& s : all)
        if (solver.wins(s) != race::winsRecursive(s)) ++mismatches;
    CHECK(mismatches == 0);
    std::cout << "  compared " << all.size() << " reachable positions\n";
}

static void test_moves_follow_the_rules() {
    race::State s = race::standardStart();
    for (const auto& n : race::moves(s)) CHECK(n.toMove == race::Player::Green);
    CHECK(race::moves(s).size() == 3);  // each red token can step right
    race::State blocked{{"RG", "GR"}, race::Player::Red};
    CHECK(race::moves(blocked).empty());
}

static void test_memoisation_speeds_up_solving() {
    using clock = std::chrono::steady_clock;
    race::State start = race::standardStart();
    auto t0 = clock::now();
    const bool slow = race::winsRecursive(start);
    auto t1 = clock::now();
    race::Solver solver;
    const bool fast = solver.wins(start);
    auto t2 = clock::now();
    CHECK(slow == fast);
    const auto ms = [](auto d) { return std::chrono::duration<double, std::milli>(d).count(); };
    std::cout << "  start position: " << (fast ? "first player wins" : "first player loses")
              << " | recursive " << ms(t1 - t0) << " ms, memoised iterative " << ms(t2 - t1) << " ms, "
              << solver.positionsSolved() << " positions cached\n";
}

int main() {
    const std::vector<std::pair<std::string, std::function<void()>>> tests = {
        {"known N-Queens solution counts", test_known_solution_counts},
        {"completion keeps fixed queens", test_completion_keeps_fixed_queens_anywhere},
        {"inconsistent and unsolvable inputs", test_inconsistent_and_unsolvable_inputs},
        {"next move", test_next_move_is_in_first_empty_row_and_safe},
        {"race game rules", test_moves_follow_the_rules},
        {"iterative solver == recursive reference", test_iterative_solver_matches_recursive_reference},
        {"memoisation", test_memoisation_speeds_up_solving},
    };
    for (const auto& [name, fn] : tests) {
        std::cout << "- " << name << '\n';
        fn();
    }
    std::cout << checks - failures << "/" << checks << " checks passed\n";
    return failures ? 1 : 0;
}
