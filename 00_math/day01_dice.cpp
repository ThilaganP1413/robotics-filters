// Day 1 — Probability by simulation.
// Goal: estimate probabilities by counting, and check them against the rules
// in notes/01_probability.md. YOU fill in the TODOs.
//
// Build & run:
//   cmake -B build && cmake --build build && ./build/00_math_day01_dice
#include <cstdio>
#include <vector>

#include "common/csv.hpp"
#include "common/rng.hpp"

int main() {
    Rng rng(42);
    const int N = 100000;  // number of trials; try 100, 10'000 and 1'000'000 too

    // ---------------------------------------------------------------------
    // Exercise 1: PMF of one fair die.
    // Roll a die N times, count each face, print count/N next to 1/6.
    // ---------------------------------------------------------------------
    std::vector<int> counts(7, 0);  // index 1..6
    // TODO: loop N times, roll = rng.uniform_int(1, 6), counts[roll]++
    for (int face = 1; face <= 6; ++face)
        std::printf("P(die=%d)  estimated %.4f   theory %.4f\n", face, double(counts[face]) / N, 1.0 / 6);

    // ---------------------------------------------------------------------
    // Exercise 2: Sum of two dice -> PMF over 2..12.
    // Write it to out/day01_two_dice.csv with columns {sum, p_est, p_theory}.
    // Theory: P(S=s) = (6 - |s - 7|) / 36   (why? count the pairs!)
    // Then plot:  python3 tools/plot.py out/day01_two_dice.csv
    // ---------------------------------------------------------------------
    // TODO

    // ---------------------------------------------------------------------
    // Exercise 3: Product rule & conditional probability.
    // A = "first die is even", B = "sum >= 9".
    // Estimate P(A), P(B), P(A and B), P(B | A) = count(A and B) / count(A).
    // Check:  P(A and B) == P(B | A) * P(A)          (product rule)
    // Are A and B independent?  i.e. is P(A and B) == P(A) * P(B) ?
    // ---------------------------------------------------------------------
    // TODO

    // ---------------------------------------------------------------------
    // Exercise 4: Sum rule / total probability.
    // P(B) = sum over a of P(B | first=a) * P(first=a).
    // Estimate each P(B | first=a) by counting, combine them, compare with P(B)
    // from Exercise 3. (This exact formula becomes the PREDICT step of every
    // Bayes filter on Day 7.)
    // ---------------------------------------------------------------------
    // TODO

    return 0;
}
