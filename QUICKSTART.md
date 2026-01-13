# 🚀 Quick Start - 3 Minutes to Running

Want to see it work immediately? Follow these 3 steps:

## Step 1: Build (30 seconds)

### On Linux/macOS:
```bash
./build.sh
```

### On Windows (Git Bash/WSL):
```bash
bash build.sh
```

### Manual build (any platform):
```bash
g++ -std=c++11 -Iinclude -o stock_simulation src/*.cpp
```

---

## Step 2: Run (10 seconds)

```bash
./stock_simulation
```

You should see:
```
✓ Loaded input.json
✓ Generated price paths for 4 shares
✓ Using strategy 2: Conservative
✓ Creating 30 wallets
...
📊 Portfolio Performance:
  Return: 15.94%
```

---

## Step 3: View Results (1 minute)

Open `output.csv` in Excel/Google Sheets:

**Columns:**
- `t` = time (0-252 days)
- `Google, Amazon, Tesla, Ferrero` = share prices
- `Google_mult, Amazon_mult, ...` = market impact multipliers
- `Google_demand, Amazon_demand, ...` = buy/sell activity
- `total_portfolio_value` = combined value of all 30 wallets

**What to plot:**
1. Share prices over time → See price evolution
2. Multipliers over time → See market impact (demand/supply effect)
3. Portfolio value over time → See overall performance

---

## 🎮 Try Different Scenarios

### Change Strategy

Edit `input.json`, line 3:
```json
"strategies": 1   // Uniform (equal allocation)
"strategies": 2   // Conservative (favors low risk)
"strategies": 3   // Return-Oriented (favors high return)
"strategies": 4   // Custom (your own allocation)
```

### Change Price Model

Edit `input.json`, line 10:
```json
"model": 1   // Markov Chain (smoother)
"model": 2   // GBM (more volatile)
```

### Change Market Liquidity

Edit `input.json`, line 14:
```json
"liquidity": 200     // Low liquidity = HIGH price impact
"liquidity": 5000    // High liquidity = LOW price impact
```

Then run again: `./stock_simulation`

---

## 📊 Understanding the Output

### Console Output
Shows final performance summary automatically

### output.csv
Detailed timestep-by-timestep data

### output.json
Structured data for programmatic analysis

---

## 🐛 Something Wrong?

**Build fails?**
- Make sure you have g++ installed
- Linux: `sudo apt-get install g++`
- macOS: `xcode-select --install`

**Can't find input.json?**
- Make sure you're running from the Sprint2 directory
- `cd /path/to/Sprint2`

**Weird results?**
- Check input.json is valid JSON (no missing commas)
- Make sure shares arrays all have same length (4 items each)

---

## 🎯 What This Simulates

- **30 investors** each with $4,000 starting cash
- **4 stocks** (Google, Amazon, Tesla, Ferrero)
- **252 trading days** (1 year)
- **Rebalancing every 5 days** (weekly)
- **Market impact**: When investors buy → price goes up, sell → price goes down
- **Multiple strategies**: Different investment approaches competing

**Key insight:** You can SEE the cause-effect relationship in the CSV:
- Look at `_demand` columns (positive = buying, negative = selling)
- Look at `_mult` columns (>1 = price boost, <1 = price drop)
- Demand today → affects multiplier → changes price tomorrow!

---

## 📚 Want More Details?

See **README.md** for:
- Complete architecture explanation
- All configuration options
- Troubleshooting guide
- Advanced usage examples

---

**That's it! You're ready to explore the simulation! 🎉**
