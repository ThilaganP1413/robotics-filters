// Day 8 — Histogram (discrete Bayes) filter: 1-D cyclic corridor robot.
// Read notes/08_histogram_filter.md. The simulation is given; YOU write
// predict(), update() and normalize().
//
//   ./build/01_bayes_histogram_histogram_filter
//   python3 01_bayes_histogram/plot_histogram.py
//
// World: N cells in a ring (cell N-1 is next to cell 0). Some cells have doors.
// Each step the robot is commanded to move +1 cell, but really moves
//   0 cells (p=0.1), 1 cell (p=0.8) or 2 cells (p=0.1).
// Then it senses "door" or "wall", correct with p=0.8 at doors and 0.9 at walls.
#include <cstdio>
#include <string>
#include <vector>

#include "common/csv.hpp"
#include "common/rng.hpp"

const int N = 60;

// Motion kernel: kernel[j] = P(actual move = commanded + (j - 1)), j = 0,1,2
const std::vector<double> kMoveKernel = {0.1, 0.8, 0.1};
const double kHitDoor = 0.8;  // P(sense door | at door)
const double kHitWall = 0.9;  // P(sense wall | at wall)

// Make belief sum to 1.
void normalize(std::vector<double>& bel) {
    // TODO
}

// PREDICT (law of total probability = a circular convolution):
//   bel_new[i] = sum_j  kernel[j] * bel[ (i - (move + j - 1)) mod N ]
// Careful with negative mod in C++:  ((a % N) + N) % N
std::vector<double> predict(const std::vector<double>& bel, int move) {
    std::vector<double> out(bel.size(), 0.0);
    // TODO
    return bel;  // <- replace with `return out;`
}

// UPDATE (Bayes): bel[i] *= P(z | cell i), then normalize.
// z = true means "sensed a door".
std::vector<double> update(const std::vector<double>& bel, bool z, const std::vector<int>& doors) {
    std::vector<double> out = bel;
    // TODO
    normalize(out);
    return out;
}

int main() {
    Rng rng(8);
    std::vector<int> doors(N, 0);
    for (int d : {2, 5, 13, 30, 31, 44}) doors[d] = 1;  // irregular -> position becomes identifiable

    int true_cell = 17;
    std::vector<double> bel(N, 1.0 / N);  // uniform: "I have no idea where I am"
    const int steps = 40;

    std::vector<std::string> header = {"k", "true_cell", "z", "map_cell"};
    for (int i = 0; i < N; ++i) header.push_back("b" + std::to_string(i));
    CsvWriter csv("out/01_histogram.csv", header);
    CsvWriter map("out/01_doors.csv", {"cell", "door"});
    for (int i = 0; i < N; ++i) map.row({double(i), double(doors[i])});

    auto log = [&](int k, int z) {
        int best = 0;
        for (int i = 1; i < N; ++i) if (bel[i] > bel[best]) best = i;
        std::vector<double> row = {double(k), double(true_cell), double(z), double(best)};
        row.insert(row.end(), bel.begin(), bel.end());
        csv.row(row);
    };
    log(0, -1);

    for (int k = 1; k <= steps; ++k) {
        // --- simulate the true robot (given) ---
        double u = rng.uniform();
        int actual = u < kMoveKernel[0] ? 0 : (u < kMoveKernel[0] + kMoveKernel[1] ? 1 : 2);
        true_cell = (true_cell + actual) % N;
        bool at_door = doors[true_cell];
        bool z = at_door ? (rng.uniform() < kHitDoor) : (rng.uniform() > kHitWall);

        // --- filter ---
        bel = predict(bel, 1);
        bel = update(bel, z, doors);
        log(k, z);
    }

    // Experiments once it works:
    //  1. Remove the update step: what happens to the belief?
    //  2. Make all doors evenly spaced (every 10 cells): can it ever localize?
    //  3. Set kHitDoor = 0.55 (bad sensor). How many steps until it is sure?
    //  4. Check that the belief sums to 1 after every step (add an assert).
    std::printf("Wrote out/01_histogram.csv\n");
    return 0;
}
