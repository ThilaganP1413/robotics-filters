// Day 2 — Bayes' theorem.
//   posterior = likelihood * prior / evidence
//   P(A | B)  = P(B | A) P(A) / P(B),   P(B) = P(B|A)P(A) + P(B|not A)P(not A)
// Read notes/02_bayes.md first. YOU fill in the TODOs.
//
//   ./build/00_math_day02_bayes && python3 00_math/plot_day02_bayes.py
#include <cstdio>
#include <vector>

#include "common/csv.hpp"
#include "common/rng.hpp"

// Binary Bayes: hypothesis H is true or false.
//   prior     = P(H)
//   lik_true  = P(observation | H)
//   lik_false = P(observation | not H)
// Return P(H | observation).
double bayes_binary(double prior, double lik_true, double lik_false) {
    // TODO
    return prior;
}

// Make the entries sum to 1 (divide by their sum). Return the sum (the "evidence").
double normalize(std::vector<double>& p) {
    // TODO
    return 1.0;
}

// Discrete Bayes update over many hypotheses:
//   posterior[i] ∝ likelihood[i] * prior[i], then normalize.
std::vector<double> bayes_update(const std::vector<double>& prior, const std::vector<double>& likelihood) {
    std::vector<double> post(prior.size(), 0.0);
    // TODO
    normalize(post);
    return post;
}

int main() {
    Rng rng(7);

    // ---------------------------------------------------------------------
    // Exercise 1: Medical test.
    // 1% of people have the disease. The test detects it 90% of the time
    // (sensitivity) and has a 5% false-positive rate.
    // Q: you test positive. P(disease | positive) = ?
    // (a) compute with bayes_binary   (b) check by simulating 1'000'000 people
    // Expected: ~0.154. Surprised? That's the base-rate effect.
    // ---------------------------------------------------------------------
    const double p_disease = 0.01, p_pos_given_d = 0.90, p_pos_given_not_d = 0.05;
    std::printf("Ex1 analytic  P(D|+) = %.4f\n", bayes_binary(p_disease, p_pos_given_d, p_pos_given_not_d));
    // TODO (b): loop over people; sample has_disease, then sample test result;
    //           among positives, count the fraction that really are sick.

    // ---------------------------------------------------------------------
    // Exercise 2: Robot door sensor (Thrun, Probabilistic Robotics, ch. 2).
    // bel(open) = 0.5. Sensor: P(sense_open | open) = 0.6,
    //                          P(sense_open | closed) = 0.2.
    // The robot senses "open" 10 times in a row. Log the belief after each
    // reading to out/day02_door.csv {k, bel_open}.  After 1 reading: 0.75.
    // Then try: what if the readings alternate open/closed?
    // P(sense_closed | open) = 1 - 0.6, P(sense_closed | closed) = 1 - 0.2.
    // ---------------------------------------------------------------------
    {
        CsvWriter csv("out/day02_door.csv", {"k", "bel_open"});
        double bel = 0.5;
        csv.row({0, bel});
        for (int k = 1; k <= 10; ++k) {
            // TODO: bel = bayes_binary(...)
            csv.row({double(k), bel});
        }
    }

    // ---------------------------------------------------------------------
    // Exercise 3: Where am I? (preview of Day 8)
    // A corridor of 10 cells. Doors at cells 0, 3, 7. The robot doesn't know
    // where it is (uniform prior). It senses "door".
    // Sensor: P(see door | at door) = 0.8, P(see door | at wall) = 0.1.
    // Build the likelihood vector, call bayes_update, write
    // out/day02_corridor.csv {cell, prior, likelihood, posterior}.
    // ---------------------------------------------------------------------
    {
        const int N = 10;
        std::vector<int> is_door = {1, 0, 0, 1, 0, 0, 0, 1, 0, 0};
        std::vector<double> prior(N, 1.0 / N), likelihood(N, 0.0);
        // TODO: fill likelihood from is_door
        std::vector<double> post = bayes_update(prior, likelihood);
        CsvWriter csv("out/day02_corridor.csv", {"cell", "prior", "likelihood", "posterior"});
        for (int i = 0; i < N; ++i) csv.row({double(i), prior[i], likelihood[i], post[i]});
    }
    std::printf("Wrote out/day02_door.csv and out/day02_corridor.csv\n");
    return 0;
}
