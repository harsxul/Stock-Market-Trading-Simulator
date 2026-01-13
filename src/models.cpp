#include "models.h"
#include <random>
#include <cmath>
#include <limits>

static double erfinv(double x) {
    if (x >= 1) return std::numeric_limits<double>::infinity();
    if (x <= -1) return -std::numeric_limits<double>::infinity();

    double a = 0.147;
    double ln = std::log(1 - x * x);
    double lna = ln / 2 + 2 / (M_PI * a) + (ln / a) / 2;
    double s = std::sqrt(std::sqrt(lna * lna - ln / a) - lna);
    return (x < 0) ? -s : s;
}

static double norminv(double p, double mu, double sigma) {
    return mu + sigma * std::sqrt(2.0) * erfinv(2 * p - 1);
}

std::vector<double> geometric_brownian_motion(double initial_value,
                                              double variance,
                                              int time_steps,
                                              double expected_return)
{
    // dt assumes 252 trading days/year
    const double dt = 1.0 / 252.0;
    const double sigma = std::sqrt(variance);

    std::vector<double> S(time_steps + 1);
    S[0] = initial_value;

    std::mt19937 gen(42); // fixed seed for reproducibility (change later if desired)
    std::normal_distribution<double> normal(0.0, 1.0);

    for (int t = 1; t <= time_steps; ++t) {
        double dW = normal(gen) * std::sqrt(dt);
        S[t] = S[t - 1] * std::exp((expected_return - 0.5 * sigma * sigma) * dt + sigma * dW);
    }
    return S;
}

std::vector<double> markov_chain(double initial_value,
                                 double variance,
                                 int time_steps,
                                 double expected_return)
{
    std::vector<double> y;
    y.reserve(time_steps + 1);
    y.push_back(initial_value);

    // Precompute EMA "trend"
    std::vector<double> EMA(time_steps + 1);
    for (int t = 0; t <= time_steps; ++t) {
        EMA[t] = std::pow(1 + expected_return, t / 252.0) * initial_value;
    }

    const double std_dev = std::sqrt(variance);

    std::mt19937 gen(42); // fixed seed for reproducibility
    std::uniform_real_distribution<double> uni(0.0, 1.0);

    for (int t = 0; t < time_steps; ++t) {
        double p = uni(gen);
        double noisy = norminv(p, EMA[t], std_dev);

        // your smoothing idea (depends on previous price)
        double next_value = (noisy + 19.0 * y.back()) / 20.0;
        y.push_back(next_value);
    }

    return y;
}
