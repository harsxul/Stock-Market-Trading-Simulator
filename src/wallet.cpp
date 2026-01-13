#include "wallet.h"
#include "market.h"
#include <stdexcept>
#include <numeric>
#include <cmath>
#include <algorithm>

Wallet::Wallet(const std::string& n, double initialCash, int stratId)
    : name(n), cash(initialCash), strategy_id(stratId) {}

void Wallet::buyInitial(const Market& market, const std::vector<double>& weights, int t) {
    if (weights.size() != market.shares.size())
        throw std::runtime_error("weights size must match number of shares");

    units.assign(market.shares.size(), 0.0);

    double initialCash = cash;
    for (size_t i = 0; i < weights.size(); ++i) {
        double money = initialCash * weights[i];
        double price = market.price(static_cast<int>(i), t);
        if (price <= 0.0) throw std::runtime_error("Share price must be > 0");
        units[i] = money / price;
    }
    cash = 0.0;
}

void Wallet::rebalance(const Market& market,
                       const std::vector<double>& targetWeights,
                       int t,
                       Market& market_mut)
{
    if (targetWeights.size() != units.size())
        throw std::runtime_error("targetWeights size must match holdings size");

    // 1) Compute current total value at time t
    double total = cash;
    std::vector<double> prices(units.size());

    for (size_t i = 0; i < units.size(); ++i) {
        prices[i] = market.price(static_cast<int>(i), t);
        total += units[i] * prices[i];
    }

    // 2) Desired units based on weights
    std::vector<double> desired_units(units.size());
    for (size_t i = 0; i < units.size(); ++i) {
        double desired_value = total * targetWeights[i];
        desired_units[i] = desired_value / prices[i];
    }

    // 3) Delta units (positive = buy, negative = sell)
    std::vector<double> delta(units.size());
    for (size_t i = 0; i < units.size(); ++i) {
        delta[i] = desired_units[i] - units[i];
    }

    // 4) Sell first (generate negative demand)
    for (size_t i = 0; i < units.size(); ++i) {
        if (delta[i] < 0.0) {
            double sell_units = std::min(-delta[i], units[i]);
            if (sell_units > 0.0) {
                units[i] -= sell_units;
                cash += sell_units * prices[i];
                market_mut.registerDemand(static_cast<int>(i), -sell_units); // selling = negative demand
            }
        }
    }

    // 5) Buy second, limited by cash (scale buys if needed)
    double total_buy_cost = 0.0;
    for (size_t i = 0; i < units.size(); ++i) {
        if (delta[i] > 0.0) total_buy_cost += delta[i] * prices[i];
    }

    double scale = 1.0;
    if (total_buy_cost > cash && total_buy_cost > 0.0) {
        scale = cash / total_buy_cost;
    }

    for (size_t i = 0; i < units.size(); ++i) {
        if (delta[i] > 0.0) {
            double buy_units = delta[i] * scale;
            double cost = buy_units * prices[i];
            if (buy_units > 0.0) {
                units[i] += buy_units;
                cash -= cost;
                market_mut.registerDemand(static_cast<int>(i), buy_units); // buying = positive demand
            }
        }
    }
}

double Wallet::value(const Market& market, int t) const {
    double total = cash;
    for (size_t i = 0; i < units.size(); ++i) {
        total += units[i] * market.price(static_cast<int>(i), t);
    }
    return total;
}
