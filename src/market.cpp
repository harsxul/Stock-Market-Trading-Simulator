#include "market.h"
#include "input_values.h"
#include <cmath>
#include <algorithm>

void Market::buildFromInput(const InputValues& in) {
    shares.clear();
    shares.reserve(in.shares.size());

    for (size_t i = 0; i < in.shares.size(); ++i) {
        Share s(in.shares[i], in.initial_value[i], in.variance[i], in.expected_return[i]);
        s.generateBasePrices(in.time_steps, in.model);
        shares.push_back(s);
    }
}

double Market::price(int i, int t) const {
    // base price * multiplier (multiplier changes over time due to demand)
    return shares[i].basePriceAt(t) * shares[i].multiplier;
}

void Market::resetDailyDemand() {
    for (auto& s : shares) {
        s.net_demand = 0.0;
    }
}

void Market::registerDemand(int shareIndex, double units) {
    shares[shareIndex].net_demand += units;
}

void Market::applyImpact(double alpha, double liquidity) {
    for (auto& s : shares) {
        double d = s.net_demand;

        // demand impact factor in (-alpha, +alpha) approx
        double impact = alpha * (d / (liquidity + std::abs(d)));

        // update multiplier; keep it positive and sane
        s.multiplier *= (1.0 + impact);
        s.multiplier = std::max(0.2, std::min(5.0, s.multiplier)); // clamp to [0.2, 5.0]

        s.net_demand = 0.0; // reset after applying
    }
}
