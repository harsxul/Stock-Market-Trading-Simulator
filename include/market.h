#ifndef MARKET_H
#define MARKET_H

#include <vector>
#include "share.h"

class InputValues; // forward declaration

class Market {
public:
    std::vector<Share> shares;

    Market() = default;

    // Build market from input configuration
    void buildFromInput(const InputValues& in);

    // price at time t for share i: base_price * multiplier
    double price(int i, int t) const;

    // Demand tracking and impact
    void resetDailyDemand();
    void registerDemand(int shareIndex, double units);
    void applyImpact(double alpha, double liquidity);
};

#endif
