#include "strategy.h"
#include "input_values.h"
#include "market.h"

#include <numeric>
#include <stdexcept>
#include <cmath>

static void normalize(std::vector<double>& w) {
    double sum = std::accumulate(w.begin(), w.end(), 0.0);
    if (sum <= 0.0) throw std::runtime_error("Cannot normalize weights: sum <= 0");
    for (double& x : w) x /= sum;
}

// Strategy 1: Uniform
std::vector<double> UniformStrategy::weights(const Market&, const InputValues& in, int) const {
    int n = (int)in.shares.size();
    if (n <= 0) return {};
    return std::vector<double>(n, 1.0 / n);
}

// Strategy 2: Conservative (MORE weight to LOWER variance)
// IMPORTANT: use inverse-variance, not variance
std::vector<double> ConservativeStrategy::weights(const Market&, const InputValues& in, int) const {
    std::vector<double> w(in.variance.size(), 0.0);
    for (size_t i = 0; i < in.variance.size(); ++i) {
        if (in.variance[i] <= 0.0) throw std::runtime_error("Variance must be > 0 for ConservativeStrategy");
        w[i] = 1.0 / in.variance[i];
    }
    normalize(w);
    return w;
}

// Strategy 3: Return-oriented (MORE weight to HIGH expected return)
std::vector<double> ReturnOrientedStrategy::weights(const Market& market, const InputValues& in, int) const {
    std::vector<double> w = in.expected_return;
    // if all expected returns are 0, normalization fails -> handle it
    bool allZero = true;
    for (double x : w) if (std::abs(x) > 1e-12) { allZero = false; break; }
    if (allZero) return UniformStrategy().weights(market, in, 0);

    normalize(w);
    return w;
}

// Strategy 4: User defined (must sum ~ 1)
std::vector<double> CustomStrategy::weights(const Market&, const InputValues& in, int) const {
    if (in.custom_allocation.size() != in.shares.size())
        throw std::runtime_error("custom_allocation must match shares length");
    std::vector<double> w = in.custom_allocation;

    double sum = std::accumulate(w.begin(), w.end(), 0.0);
    if (sum < 0.999 || sum > 1.001)
        throw std::runtime_error("custom_allocation must sum to 1");

    return w;
}

std::unique_ptr<Strategy> makeStrategy(int strategy_id) {
    switch (strategy_id) {
        case 1: return std::unique_ptr<Strategy>(new UniformStrategy());
        case 2: return std::unique_ptr<Strategy>(new ConservativeStrategy());
        case 3: return std::unique_ptr<Strategy>(new ReturnOrientedStrategy());
        case 4: return std::unique_ptr<Strategy>(new CustomStrategy());
        default: throw std::runtime_error("strategy_id must be 1..4");
    }
}
