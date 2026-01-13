#include "input_values.h"
#include <stdexcept>
#include <fstream>
#include <cmath>
#include "third_party/json.hpp"

using nlohmann::json;

InputValues InputValues::fromJsonFile(const std::string& path) {
    std::ifstream f(path);
    if (!f) throw std::runtime_error("Could not open input json: " + path);

    json j;
    f >> j;

    InputValues in; // start with defaults

    // Only overwrite if present (nice UX)
    if (j.contains("fund")) in.fund = j.at("fund").get<int>();
    if (j.contains("strategies")) in.strategies = j.at("strategies").get<int>();
    if (j.contains("custom_allocation")) 
        in.custom_allocation = j.at("custom_allocation").get<std::vector<double>>();

    if (j.contains("shares")) 
        in.shares = j.at("shares").get<std::vector<std::string>>();
    if (j.contains("variance")) 
        in.variance = j.at("variance").get<std::vector<double>>();
    if (j.contains("expected_return")) 
        in.expected_return = j.at("expected_return").get<std::vector<double>>();
    if (j.contains("initial_value")) 
        in.initial_value = j.at("initial_value").get<std::vector<double>>();

    if (j.contains("time_steps")) in.time_steps = j.at("time_steps").get<int>();
    if (j.contains("model")) in.model = j.at("model").get<int>();

    // Trading and impact parameters
    if (j.contains("num_wallets")) in.num_wallets = j.at("num_wallets").get<int>();
    if (j.contains("rebalance_period")) in.rebalance_period = j.at("rebalance_period").get<int>();
    if (j.contains("impact_alpha")) in.impact_alpha = j.at("impact_alpha").get<double>();
    if (j.contains("liquidity")) in.liquidity = j.at("liquidity").get<double>();

    in.validate();
    return in;
}

void InputValues::validate() const {
    const size_t n = shares.size();
    if (n == 0) throw std::runtime_error("shares must not be empty.");

    if (variance.size() != n || expected_return.size() != n || initial_value.size() != n)
        throw std::runtime_error("variance/expected_return/initial_value must match shares length.");

    if (strategies < 1 || strategies > 4)
        throw std::runtime_error("strategies must be between 1 and 4.");

    if (time_steps <= 0)
        throw std::runtime_error("time_steps must be positive.");

    if (model != 1 && model != 2)
        throw std::runtime_error("model must be 1 or 2.");

    if (strategies == 4) {
        if (custom_allocation.size() != n)
            throw std::runtime_error("custom_allocation must match shares length when strategies==4.");

        double sum = 0.0;
        for (double w : custom_allocation) sum += w;
        // tolerate minor floating point error
        if (std::abs(sum - 1.0) > 0.001)
            throw std::runtime_error("custom_allocation must sum to 1.");
    }
}
