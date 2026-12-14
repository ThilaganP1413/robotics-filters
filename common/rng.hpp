#pragma once
// Seeded random numbers. A fixed seed makes every run identical, which is
// what you want while debugging a filter.
#include <random>

class Rng {
public:
    explicit Rng(unsigned seed = 42) : gen_(seed) {}

    // Sample from a Gaussian N(mean, stddev^2). Note: stddev, NOT variance.
    double normal(double mean = 0.0, double stddev = 1.0) {
        return std::normal_distribution<double>(mean, stddev)(gen_);
    }
    // Uniform real number in [lo, hi).
    double uniform(double lo = 0.0, double hi = 1.0) {
        return std::uniform_real_distribution<double>(lo, hi)(gen_);
    }
    // Uniform integer in [lo, hi] (both ends included).
    int uniform_int(int lo, int hi) {
        return std::uniform_int_distribution<int>(lo, hi)(gen_);
    }
    std::mt19937& engine() { return gen_; }

private:
    std::mt19937 gen_;
};
