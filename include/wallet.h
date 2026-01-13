#ifndef WALLET_H
#define WALLET_H

#include <string>
#include <vector>

class Market; // forward declaration (so wallet.h doesn't need to include market.h)

class Wallet {
public:
    std::string name;
    double cash;

    // units[i] = how many units of share i we own
    std::vector<double> units;

    int strategy_id; // 1..4 (for now)

    Wallet(const std::string& n, double initialCash, int stratId);

    // Buy initial holdings based on weights at time t
    void buyInitial(const Market& market, const std::vector<double>& weights, int t);

    // Rebalance holdings to match target weights (sell first, then buy)
    void rebalance(const Market& market,
                   const std::vector<double>& targetWeights,
                   int t,
                   Market& market_mut);

    // value = cash + sum(units[i] * market price)
    double value(const Market& market, int t) const;
};

#endif
