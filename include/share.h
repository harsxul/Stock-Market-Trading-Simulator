#ifndef SHARE_H
#define SHARE_H

#include <string>
#include <vector>

class Share {
public:
    std::string name;
    double startValue;
    double variance;
    double expected_return;

    // In sprint 2 we'll store simulated base prices here
    std::vector<double> base_prices;

    // Market impact tracking
    double multiplier = 1.0;   // applied to base price
    double net_demand = 0.0;   // aggregated units bought-sold in one day

    Share(const std::string& n, double s, double v, double e);

    // For now: return base price at time t (if available)
    double basePriceAt(int t) const;

    // Generate base_prices using selected model (1=Markov, 2=GBM)
    void generateBasePrices(int time_steps, int model);
};

#endif
