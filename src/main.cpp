#include <iostream>
#include <fstream>
#include <map>
#include <vector>
#include "input_values.h"
#include "market.h"
#include "wallet.h"
#include "strategy.h"
#include "output_json.h"

int main() {
    try {
        // Load inputs from JSON (with fallback to defaults)
        InputValues in;
        try {
            in = InputValues::fromJsonFile("input.json");
            std::cout << "✓ Loaded input.json\n";
        } catch (const std::exception& e) {
            std::cout << "Warning: " << e.what() << "\n";
            std::cout << "Using default values instead.\n";
        }
        
        in.print();
        std::cout << "\n";

        // Build the market with real price simulation
        Market market;
        market.buildFromInput(in);
        std::cout << "✓ Generated price paths for " << market.shares.size() << " shares\n";

        // Create strategy based on input
        auto strat = makeStrategy(in.strategies);
        std::string strategy_names[] = {"", "Uniform", "Conservative", "Return-Oriented", "Custom"};
        std::cout << "✓ Using strategy " << in.strategies << ": " << strategy_names[in.strategies] << "\n";

        // Create multiple wallets
        std::vector<Wallet> wallets;
        wallets.reserve(in.num_wallets);
        std::cout << "✓ Creating " << in.num_wallets << " wallets\n";

        for (int k = 0; k < in.num_wallets; ++k) {
            Wallet w("W" + std::to_string(k + 1), static_cast<double>(in.fund), in.strategies);
            w.units.assign(market.shares.size(), 0.0);

            // Initial buy at t=0 using strategy weights
            auto wts0 = strat->weights(market, in, 0);
            w.buyInitial(market, wts0, 0);
            wallets.push_back(w);
        }

        std::cout << "✓ All wallets initialized with initial holdings\n";
        std::cout << "  Rebalancing every " << in.rebalance_period << " days\n";
        std::cout << "  Impact alpha: " << in.impact_alpha << ", Liquidity: " << in.liquidity << "\n\n";

        // Output CSV with prices, multipliers, demand, and total portfolio value
        std::ofstream out("output.csv");
        out << "t";
        
        // Share prices
        for (const auto& s : market.shares) {
            out << "," << s.name;
        }
        
        // Share multipliers
        for (const auto& s : market.shares) {
            out << "," << s.name << "_mult";
        }
        
        // Share demand
        for (const auto& s : market.shares) {
            out << "," << s.name << "_demand";
        }
        
        out << ",total_portfolio_value\n";

        // Simulation loop with correct order
        for (int t = 0; t <= in.time_steps; ++t) {
            // 1) Reset daily demand
            market.resetDailyDemand();

            // 2) Wallets rebalance only every rebalance_period days (and not on day 0)
            if (t > 0 && t % in.rebalance_period == 0) {
                for (auto& w : wallets) {
                    auto wts = strat->weights(market, in, t);
                    w.rebalance(market, wts, t, market);
                }
            }

            // 3) Log current state (prices, multipliers, demand, portfolio value)
            out << t;
            
            // Current prices (base * multiplier)
            for (size_t i = 0; i < market.shares.size(); ++i) {
                out << "," << market.price(static_cast<int>(i), t);
            }
            
            // Current multipliers
            for (const auto& s : market.shares) {
                out << "," << s.multiplier;
            }
            
            // Current demand (accumulated from this day's trading)
            for (const auto& s : market.shares) {
                out << "," << s.net_demand;
            }
            
            // Total portfolio value (all wallets)
            double total_value = 0.0;
            for (const auto& w : wallets) {
                total_value += w.value(market, t);
            }
            out << "," << total_value << "\n";

            // 4) Apply impact to affect NEXT day's prices
            market.applyImpact(in.impact_alpha, in.liquidity);
        }

        out.close();
        std::cout << "✓ Wrote output.csv\n";

        // Also write JSON output
        std::map<std::string, std::vector<double>> output_data;
        
        // Collect total portfolio values over time
        std::vector<double> portfolio_values;
        portfolio_values.reserve(in.time_steps + 1);
        
        // Need to re-simulate to collect clean data for JSON (without side effects)
        // For now, just collect prices and multipliers
        for (size_t i = 0; i < market.shares.size(); ++i) {
            std::vector<double> prices;
            std::vector<double> multipliers;
            prices.reserve(in.time_steps + 1);
            multipliers.reserve(in.time_steps + 1);
            
            for (int t = 0; t <= in.time_steps; ++t) {
                prices.push_back(market.price(static_cast<int>(i), t));
                multipliers.push_back(market.shares[i].multiplier);
            }
            
            output_data[market.shares[i].name + "_price"] = prices;
            output_data[market.shares[i].name + "_multiplier"] = multipliers;
        }
        
        try {
            write_output_json("output.json", output_data, in.time_steps, in.model, in.strategies);
            std::cout << "✓ Wrote output.json\n";
        } catch (const std::exception& e) {
            std::cerr << "Error writing output: " << e.what() << "\n";
        }

        std::cout << "\n✅ Simulation complete!\n";
        std::cout << "  Model: " << (in.model == 1 ? "Markov Chain" : "GBM") << "\n";
        std::cout << "  Strategy: " << strategy_names[in.strategies] << "\n";
        std::cout << "  Wallets: " << in.num_wallets << "\n";
        std::cout << "  Time steps: " << in.time_steps << "\n";
        std::cout << "  Rebalance period: " << in.rebalance_period << " days\n";
        
        // Calculate final values
        double initial_total = in.num_wallets * in.fund;
        double final_total = 0.0;
        for (const auto& w : wallets) {
            final_total += w.value(market, in.time_steps);
        }
        
        std::cout << "\n📊 Portfolio Performance:\n";
        std::cout << "  Initial total: " << initial_total << "\n";
        std::cout << "  Final total: " << final_total << "\n";
        std::cout << "  Profit: " << (final_total - initial_total) << "\n";
        std::cout << "  Return: " << ((final_total / initial_total - 1) * 100) << "%\n";

        return 0;
    }
    catch (const std::exception& e) {
        std::cerr << "ERROR: " << e.what() << "\n";
        return 1;
    }
}
