# 📈 Stock Market Simulation - Sprint 2

A sophisticated multi-agent stock market simulator built with Object-Oriented Programming (OOP) in C++. This project simulates a realistic stock market with multiple investors, trading strategies, and market impact dynamics where demand affects prices.

---

## 🎯 Project Overview

This simulator models a stock market ecosystem where:
- **30+ investors (wallets)** trade simultaneously
- **4 different investment strategies** compete for returns
- **Trading activity creates demand** that impacts future prices
- **Market responds to supply/demand dynamics** with price multipliers
- **2 price models**: Markov Chain and Geometric Brownian Motion (GBM)

### Sprint 2 Key Features ✨

✅ **Object-Oriented Architecture**: Clean separation using Share, Market, Wallet, and Strategy classes  
✅ **Interconnection**: Wallets trade → Market tracks demand → Prices adjust  
✅ **Cause-Effect Relationships**: Observable impact of trading on future prices  
✅ **Multiple Strategies**: Uniform, Conservative, Return-Oriented, and Custom allocation  
✅ **JSON Configuration**: Fully configurable via `input.json`  
✅ **Rich Output**: CSV with prices, multipliers, demand, and portfolio values  

---

## 🛠️ Requirements & Dependencies

### Required Software

1. **C++ Compiler** with C++11 support
   - Linux/macOS: `g++` (version 4.8.1+)
   - macOS: Xcode Command Line Tools
   - Windows: MinGW-w64 or MSVC

2. **Build Tools** (optional but recommended)
   - `cmake` (version 3.10+) for easier building
   - Or just use `g++` directly

### Included Dependencies

- **nlohmann/json** library (included in `include/third_party/json.hpp`)
  - Single-header JSON library for C++
  - Already bundled - no installation needed!

### Operating System

- ✅ Linux
- ✅ macOS
- ✅ Windows (with MinGW or WSL)

---

## 📦 Quick Start Guide

### Step 1: Clone/Extract the Project

```bash
cd /path/to/Sprint2
```

Your directory should look like:
```
Sprint2/
├── include/          # Header files
├── src/              # Implementation files
├── input.json        # Configuration file
├── CMakeLists.txt    # Build configuration
└── README.md         # This file
```

### Step 2: Build the Project

#### Option A: Using g++ directly (Simplest)

```bash
g++ -std=c++11 -Iinclude -o stock_simulation \
    src/main.cpp \
    src/share.cpp \
    src/market.cpp \
    src/wallet.cpp \
    src/strategy.cpp \
    src/models.cpp \
    src/input_values.cpp \
    src/output_json.cpp
```

#### Option B: Using CMake (Recommended)

```bash
mkdir -p build
cd build
cmake ..
cmake --build .
cd ..
```

The executable will be in the `build/` directory.

### Step 3: Run the Simulation

```bash
# If built with g++ (Option A)
./stock_simulation

# If built with cmake (Option B)
./build/stock_simulation
```

### Expected Output

```
✓ Loaded input.json
✓ Generated price paths for 4 shares
✓ Using strategy 2: Conservative
✓ Creating 30 wallets
✓ Wrote output.csv
✓ Wrote output.json

📊 Portfolio Performance:
  Initial total: 120000
  Final total: 139132
  Return: 15.94%
```

---

## ⚙️ Configuration

All simulation parameters are in **`input.json`**:

```json
{
  "fund": 4000,                    // Initial cash per wallet
  "strategies": 2,                 // 1=Uniform, 2=Conservative, 3=Return-Oriented, 4=Custom
  "custom_allocation": [0.25, 0.25, 0.25, 0.25],  // For strategy 4
  
  "shares": ["Google", "Amazon", "Tesla", "Ferrero"],
  "variance": [0.04, 0.035, 0.03, 0.045],          // Risk levels
  "expected_return": [0.10, 0.05, 0.2, 0.25],      // Annual returns
  "initial_value": [10.34, 1.92, 5.23, 4.01],      // Starting prices
  
  "time_steps": 252,               // Trading days (252 = 1 year)
  "model": 1,                      // 1=Markov Chain, 2=GBM
  
  "num_wallets": 30,               // Number of investors
  "rebalance_period": 5,           // Rebalance every N days
  "impact_alpha": 0.02,            // Price impact strength
  "liquidity": 200                 // Market liquidity (lower = more impact)
}
```

### Try Different Scenarios

**High liquidity market** (small price impact):
```json
"liquidity": 5000
```

**Low liquidity market** (large price impact):
```json
"liquidity": 200
```

**More aggressive rebalancing**:
```json
"rebalance_period": 2
```

---

## 📊 Output Files

### 1. `output.csv`

Detailed time-series data with columns:
- `t`: Time step (0-252)
- `Google, Amazon, Tesla, Ferrero`: Current prices (base × multiplier)
- `Google_mult, Amazon_mult, ...`: Price multipliers (impact of demand)
- `Google_demand, Amazon_demand, ...`: Net buy/sell units that day
- `total_portfolio_value`: Sum of all 30 wallets

**Example row:**
```csv
5,10.35,1.93,5.24,4.02,1.0003,0.9977,1.0004,0.9999,3.39,-26.30,4.11,-1.48,120263
```
At day 5: Amazon had -26.3 demand (selling), causing multiplier to drop to 0.9977

### 2. `output.json`

Structured output with:
- Metadata (time_steps, model, strategy)
- Time series data for all shares (prices, multipliers)

---

## 🏗️ Project Architecture

### Object-Oriented Design

```
┌─────────────────────────────────────────────────────┐
│                    MAIN LOOP                        │
│  • Loads configuration from input.json              │
│  • Creates market, wallets, and strategy            │
│  • Runs day-by-day simulation                       │
└─────────────────────────────────────────────────────┘
                          │
        ┌─────────────────┼─────────────────┐
        ▼                 ▼                 ▼
   ┌─────────┐      ┌──────────┐     ┌──────────┐
   │ Market  │      │ Wallets  │     │Strategy  │
   │         │      │  (×30)   │     │          │
   └─────────┘      └──────────┘     └──────────┘
        │                 │                 │
        │                 │                 │
        ▼                 ▼                 ▼
   Contains          Holds units       Returns
   4 Shares          + cash            weights
```

### Core Classes

#### 1. **Share** (`share.h` / `share.cpp`)
Represents a stock/security with:
- Name, variance, expected return, starting price
- Base price path (from Markov/GBM simulation)
- **Multiplier**: Tracks market impact (demand → price change)
- **Net demand**: Accumulates buy/sell orders each day

```cpp
class Share {
    std::string name;
    double variance, expected_return;
    std::vector<double> base_prices;  // Simulated prices
    double multiplier = 1.0;          // Market impact
    double net_demand = 0.0;          // Daily trading volume
};
```

#### 2. **Market** (`market.h` / `market.cpp`)
Central marketplace that:
- Contains all shares
- Tracks demand from all wallets
- Applies impact to adjust future prices
- Provides current prices (base × multiplier)

```cpp
class Market {
    std::vector<Share> shares;
    
    void resetDailyDemand();
    void registerDemand(int shareIdx, double units);
    void applyImpact(double alpha, double liquidity);
    double price(int i, int t) const;
};
```

**Market Impact Formula:**
```cpp
impact = alpha * (demand / (liquidity + |demand|))
multiplier *= (1 + impact)
actual_price = base_price * multiplier
```

#### 3. **Wallet** (`wallet.h` / `wallet.cpp`)
Represents an investor with:
- Cash holdings
- Units of each share owned
- Strategy ID
- Methods to buy initially and rebalance

```cpp
class Wallet {
    std::string name;
    double cash;
    std::vector<double> units;
    int strategy_id;
    
    void buyInitial(...);
    void rebalance(...);  // Sells overweight, buys underweight
    double value(...);    // Total portfolio value
};
```

#### 4. **Strategy** (`strategy.h` / `strategy.cpp`)
Abstract base class with 4 implementations:

**Strategy 1: Uniform**
- Equal allocation to all shares (25% each)

**Strategy 2: Conservative**
- More weight to LOW variance shares
- Formula: `weight[i] = (1/variance[i]) / sum(1/variance)`

**Strategy 3: Return-Oriented**
- More weight to HIGH expected return shares
- Formula: `weight[i] = expected_return[i] / sum(expected_return)`

**Strategy 4: Custom**
- User-defined allocation from JSON

```cpp
class Strategy {
    virtual std::vector<double> weights(
        const Market& market,
        const InputValues& in,
        int t
    ) const = 0;
};
```

#### 5. **Models** (`models.h` / `models.cpp`)
Price generation algorithms:

**Markov Chain** (Model 1):
- Mean-reverting with trend (EMA)
- Smoother price paths
- Formula: `price[t] = (noise + 19×price[t-1]) / 20`

**Geometric Brownian Motion** (Model 2):
- Standard financial model
- More realistic volatility
- Formula: `S[t] = S[t-1] × exp((μ - σ²/2)dt + σ√dt × Z)`

---

## 🔄 Simulation Flow

### Day-by-Day Process

```
For each day t = 0 to 252:
  
  1. Reset daily demand for all shares
  
  2. IF (t % rebalance_period == 0):
       For each wallet:
         - Get target weights from strategy
         - Sell overweight positions
         - Buy underweight positions
         - Register demand with market
  
  3. Record current state to CSV:
       - Prices (base × multiplier)
       - Multipliers
       - Net demand
       - Total portfolio value
  
  4. Apply market impact:
       - Calculate impact from demand/liquidity
       - Update multipliers
       - Reset demand counters
```

### Cause-Effect Example

**Day 5: Rebalancing occurs**
1. 30 wallets want more Tesla (low variance)
2. Total demand: +120 units bought
3. Market registers: `Tesla.net_demand = +120`
4. Impact calculated: `+120 / (200 + 120) = +0.375`
5. With alpha=0.02: `impact = 0.02 × 0.375 = +0.0075`
6. Multiplier updated: `Tesla.multiplier = 1.0 × 1.0075 = 1.0075`
7. **Day 6: Tesla price is 0.75% higher due to demand!**

---

## 📈 Understanding Results

### CSV Analysis

Open `output.csv` in Excel/Google Sheets and create plots:

**Plot 1: Share Prices Over Time**
- X-axis: `t` (time)
- Y-axis: `Google`, `Amazon`, `Tesla`, `Ferrero`
- Shows price evolution

**Plot 2: Market Impact (Multipliers)**
- X-axis: `t`
- Y-axis: `Google_mult`, `Amazon_mult`, etc.
- Multipliers > 1.0 = buying pressure
- Multipliers < 1.0 = selling pressure

**Plot 3: Portfolio Value**
- X-axis: `t`
- Y-axis: `total_portfolio_value`
- Shows overall performance

### Interpreting Multipliers

```
Multiplier = 1.05  →  +5% price boost from demand
Multiplier = 0.98  →  -2% price drop from selling
Multiplier = 1.00  →  No net trading activity
```

---

## 🧪 Testing Different Scenarios

### Experiment 1: Strategy Comparison

Run all 4 strategies and compare returns:

```bash
# Edit input.json: "strategies": 1
./stock_simulation

# Edit input.json: "strategies": 2
./stock_simulation

# Edit input.json: "strategies": 3
./stock_simulation

# Compare final portfolio values
```

### Experiment 2: Liquidity Impact

**Low liquidity** (prices very responsive):
```json
"liquidity": 100
```

**High liquidity** (prices barely move):
```json
"liquidity": 10000
```

Compare the `_mult` columns in `output.csv`

### Experiment 3: Rebalancing Frequency

**Daily rebalancing**:
```json
"rebalance_period": 1
```

**Monthly rebalancing**:
```json
"rebalance_period": 21
```

---

## 🐛 Troubleshooting

### Build Errors

**Error: `json.hpp` not found**
```
Make sure include/third_party/json.hpp exists
```

**Error: `c++11` not recognized**
```bash
# Try with explicit version
g++ -std=gnu++11 ...
```

### Runtime Errors

**Error: "Could not open input json"**
```bash
# Make sure input.json is in the same directory as executable
cp input.json build/  # If using cmake
```

**Error: "strategy_id must be 1..4"**
```
Check "strategies" value in input.json (must be 1, 2, 3, or 4)
```

**Error: "custom_allocation must sum to 1"**
```
For strategy 4, ensure custom_allocation values sum to 1.0
Example: [0.25, 0.25, 0.25, 0.25]
```

---

## 📁 File Structure

```
Sprint2/
├── README.md                  # This file
├── CMakeLists.txt             # Build configuration
├── input.json                 # Simulation parameters
│
├── include/                   # Header files (.h)
│   ├── share.h                # Share class definition
│   ├── market.h               # Market class definition
│   ├── wallet.h               # Wallet class definition
│   ├── strategy.h             # Strategy classes (4 types)
│   ├── models.h               # Price models (Markov/GBM)
│   ├── input_values.h         # Configuration structure
│   ├── output_json.h          # JSON output writer
│   └── third_party/
│       └── json.hpp           # nlohmann/json library
│
├── src/                       # Implementation files (.cpp)
│   ├── main.cpp               # Entry point & simulation loop
│   ├── share.cpp              # Share implementation
│   ├── market.cpp             # Market + impact logic
│   ├── wallet.cpp             # Wallet + rebalancing
│   ├── strategy.cpp           # All 4 strategies
│   ├── models.cpp             # Markov & GBM algorithms
│   ├── input_values.cpp       # JSON parsing
│   └── output_json.cpp        # JSON output
│
└── output/                    # Generated after running
    ├── output.csv             # Time series data
    └── output.json            # Structured results
```

---

## 🎓 Sprint 2 Learning Objectives

This project demonstrates:

### 1. Object-Oriented Programming (OOP)
- **Encapsulation**: Each class manages its own data
- **Inheritance**: Strategy base class with 4 derived classes
- **Polymorphism**: Strategy selection via virtual functions
- **Abstraction**: Clean interfaces between components

### 2. System Interconnection
- Wallets interact with Market
- Market aggregates demand
- Demand affects Share prices
- Circular feedback loop

### 3. Cause-Effect Relationships
- Observable in output data
- Trading → Demand → Price multipliers → Future prices
- Quantifiable impact with configurable parameters

### 4. Multi-Agent Simulation
- 30 independent wallets
- Competing strategies
- Emergent market behavior

---

## 🚀 Advanced Usage

### Custom Shares

Add your own stocks in `input.json`:

```json
{
  "shares": ["Apple", "Microsoft", "NVIDIA", "Meta"],
  "variance": [0.035, 0.030, 0.055, 0.050],
  "expected_return": [0.15, 0.12, 0.25, 0.18],
  "initial_value": [150.0, 300.0, 450.0, 280.0]
}
```

### Custom Strategy Allocation

For fine-grained control:

```json
{
  "strategies": 4,
  "custom_allocation": [0.5, 0.2, 0.2, 0.1]
}
```
This allocates: 50% first share, 20% second, 20% third, 10% fourth

### Longer Simulations

Multi-year simulation:

```json
{
  "time_steps": 1260  // 5 years × 252 trading days
}
```

---

## 📚 References & Further Reading

### Implemented Models

1. **Geometric Brownian Motion (GBM)**
   - Standard model for stock prices
   - Used in Black-Scholes option pricing
   - Formula: dS = μS dt + σS dW

2. **Markov Chain**
   - State-based price evolution
   - Mean-reverting behavior
   - Smoothed with exponential moving average

### Market Impact

- Based on supply/demand equilibrium
- Formula: `impact = α × (demand / (L + |demand|))`
- Where α = impact strength, L = liquidity

---

## 👥 Credits

**Sprint 2 Project** - Multi-Agent Stock Market Simulator  
Built with C++11 using modern OOP principles

**Dependencies:**
- [nlohmann/json](https://github.com/nlohmann/json) - JSON for Modern C++

---

## 📝 License

This is an educational project for coursework demonstration.

---

## 🤝 Support

If your friend has questions:

1. **Check the Troubleshooting section** above
2. **Verify input.json** is properly formatted
3. **Try the Quick Start** with default settings first
4. **Review the output.csv** to see if simulation ran

**Common first run:**
```bash
# From Sprint2 directory
g++ -std=c++11 -Iinclude -o stock_simulation src/*.cpp
./stock_simulation
# Should see: ✓ Loaded input.json ... Simulation complete!
```

---

## 🎯 Quick Command Reference

```bash
# Build (simple)
g++ -std=c++11 -Iinclude -o stock_simulation src/*.cpp

# Build (cmake)
mkdir build && cd build && cmake .. && cmake --build ..

# Run
./stock_simulation

# View first 20 rows of output
head -20 output.csv

# View final results
tail -5 output.csv

# Change strategy (edit input.json)
# "strategies": 1  # Uniform
# "strategies": 2  # Conservative
# "strategies": 3  # Return-Oriented
# "strategies": 4  # Custom
```

---

**🎉 Happy Simulating! 🎉**

For detailed results analysis, see the terminal output after running. The simulation provides comprehensive performance metrics and interpretations automatically.
