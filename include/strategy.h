#ifndef STRATEGY_H
#define STRATEGY_H

#include <vector>
#include <memory>

class Market;
struct InputValues;

class Strategy {
public:
    virtual ~Strategy() = default;

    // Return weights per share (must sum to ~1)
    // t is included so later you can use recent market info.
    virtual std::vector<double> weights(const Market& market,
                                        const InputValues& in,
                                        int t) const = 0;
};

class UniformStrategy : public Strategy {
public:
    std::vector<double> weights(const Market& market, const InputValues& in, int t) const override;
};

class ConservativeStrategy : public Strategy {
public:
    std::vector<double> weights(const Market& market, const InputValues& in, int t) const override;
};

class ReturnOrientedStrategy : public Strategy {
public:
    std::vector<double> weights(const Market& market, const InputValues& in, int t) const override;
};

class CustomStrategy : public Strategy {
public:
    std::vector<double> weights(const Market& market, const InputValues& in, int t) const override;
};

// Factory helper (creates strategy based on in.strategies)
std::unique_ptr<Strategy> makeStrategy(int strategy_id);

#endif
