#ifndef INPUT_VALUES_H
#define INPUT_VALUES_H

#include <vector>
#include <string>
#include <iostream>

struct InputValues {
    int fund = 4000;
    int strategies = 2; // 1-4
    std::vector<double> custom_allocation = {0.25, 0.25, 0.25, 0.25};

    std::vector<std::string> shares = {"Google", "Amazon", "Tesla", "Ferrero"};
    std::vector<double> variance = {0.04, 0.035, 0.03, 0.045};
    std::vector<double> expected_return = {0.10, 0.05, 0.2, 0.25};
    std::vector<double> initial_value = {10.34, 1.92, 5.23, 4.01};

    int time_steps = 252 * 1;
    int model = 1;

    // Trading and market impact parameters
    int num_wallets = 10;         // number of simulated investors
    int rebalance_period = 5;     // rebalance every N days (5 ≈ weekly)
    double impact_alpha = 0.01;   // impact strength
    double liquidity = 1000.0;    // "supply depth" / market liquidity

    // JSON I/O methods
    static InputValues fromJsonFile(const std::string& path);
    void validate() const;

    void print() const {
        std::cout << "fund=" << fund
                  << ", strategies=" << strategies
                  << ", time_steps=" << time_steps
                  << ", model=" << model << "\n";

        std::cout << "shares:\n";
        for (size_t i = 0; i < shares.size(); ++i) {
            std::cout << "  " << shares[i]
                      << " start=" << initial_value[i]
                      << " var=" << variance[i]
                      << " er=" << expected_return[i] << "\n";
        }
    }
};

#endif
