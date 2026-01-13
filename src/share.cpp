#include "share.h"
#include "models.h"

Share::Share(const std::string& n, double s, double v, double e)
    : name(n), startValue(s), variance(v), expected_return(e) {}

double Share::basePriceAt(int t) const {
    if (t < 0 || t >= static_cast<int>(base_prices.size())) return startValue;
    return base_prices[t];
}

void Share::generateBasePrices(int time_steps, int model) {
    if (model == 1) {
        base_prices = markov_chain(startValue, variance, time_steps, expected_return);
    } else {
        base_prices = geometric_brownian_motion(startValue, variance, time_steps, expected_return);
    }
}
