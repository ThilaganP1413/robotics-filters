// Day 3 — Expectation, variance, the Gaussian, and the two Gaussian facts
// that ARE the 1-D Kalman filter:
//   product of Gaussians -> UPDATE    sum of Gaussians -> PREDICT
// Read notes/03_gaussian.md. YOU fill in the TODOs.
//
//   ./build/00_math_day03_gaussian && python3 00_math/plot_day03_gaussian.py
#include <cmath>
#include <cstdio>
#include <vector>

#include "common/angles.hpp"
#include "common/csv.hpp"
#include "common/rng.hpp"

// N(x; mu, var) = 1/sqrt(2*pi*var) * exp( -(x-mu)^2 / (2*var) )
double gaussian_pdf(double x, double mu, double var) {
    // TODO
    return 0.0;
}

double sample_mean(const std::vector<double>& v) {
    // TODO: (1/N) * sum
    return 0.0;
}

double sample_variance(const std::vector<double>& v) {
    // TODO: (1/(N-1)) * sum (x - mean)^2      (why N-1? see notes)
    return 0.0;
}

struct Gauss { double mu, var; };

// Closed form for the (normalized) product N(mu1,var1) * N(mu2,var2):
//   mu  = (var2*mu1 + var1*mu2) / (var1 + var2)
//   var = (var1*var2) / (var1 + var2)
// Derive it yourself in the notes before typing it in!
Gauss gaussian_product(Gauss a, Gauss b) {
    // TODO
    return a;
}

// Distribution of X + Y for independent Gaussians X, Y:
//   mu = mu1 + mu2,  var = var1 + var2
Gauss gaussian_sum(Gauss a, Gauss b) {
    // TODO
    return a;
}

int main() {
    Rng rng(3);

    // Exercise 1: draw 50'000 samples from N(2, 0.5^2). Estimate mean and
    // variance. Write them to out/day03_samples.csv {value} and plot the
    // histogram against gaussian_pdf (the python script does that).
    {
        const double mu = 2.0, sigma = 0.5;
        std::vector<double> xs;
        // TODO: fill xs with rng.normal(mu, sigma)
        CsvWriter csv("out/day03_samples.csv", {"value"});
        for (double x : xs) csv.row({x});
        std::printf("Ex1 mean %.4f (theory %.4f)  var %.4f (theory %.4f)\n",
                    sample_mean(xs), mu, sample_variance(xs), sigma * sigma);
    }

    // Exercise 2: Product. Prior belief N(10, 4), measurement N(12, 1).
    // Multiply the two pdfs point by point on a grid x in [0, 20], normalize
    // numerically (sum * dx = 1), find the numeric mean/variance, and compare
    // with gaussian_product. Expect mu = 11.6, var = 0.8.
    // Notice: the result is NARROWER than both. Information adds up.
    {
        Gauss prior{10, 4}, meas{12, 1};
        const double dx = 0.01;
        CsvWriter csv("out/day03_product.csv", {"x", "prior", "meas", "product_numeric", "product_closed"});
        std::vector<double> xs, prod;
        for (double x = 0; x <= 20; x += dx) {
            xs.push_back(x);
            prod.push_back(gaussian_pdf(x, prior.mu, prior.var) * gaussian_pdf(x, meas.mu, meas.var));
        }
        // TODO: normalize prod; numeric mean = sum x*p*dx; var = sum (x-mean)^2*p*dx
        double num_mu = 0.0, num_var = 0.0;
        Gauss closed = gaussian_product(prior, meas);
        std::printf("Ex2 numeric mu %.4f var %.4f | closed mu %.4f var %.4f\n", num_mu, num_var, closed.mu, closed.var);
        for (size_t i = 0; i < xs.size(); ++i)
            csv.row({xs[i], gaussian_pdf(xs[i], prior.mu, prior.var), gaussian_pdf(xs[i], meas.mu, meas.var),
                     prod[i], gaussian_pdf(xs[i], closed.mu, closed.var)});
    }

    // Exercise 3: Sum. Robot at N(5, 0.5); it moves by N(2, 0.3).
    // Sample both, add, estimate mean/var; compare with gaussian_sum.
    // Notice: the result is WIDER. Moving loses information.
    {
        Gauss pos{5, 0.5}, move{2, 0.3};
        std::vector<double> s;
        // TODO: s.push_back(sample of pos + sample of move), 50'000 times
        Gauss closed = gaussian_sum(pos, move);
        std::printf("Ex3 sampled mu %.4f var %.4f | closed mu %.4f var %.4f\n",
                    sample_mean(s), sample_variance(s), closed.mu, closed.var);
    }
    return 0;
}
