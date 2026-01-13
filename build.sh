#!/bin/bash
# Build script for Sprint 2 Stock Market Simulator
# Makes building easy across different platforms

echo "=================================="
echo "Sprint 2 - Stock Market Simulator"
echo "=================================="
echo ""

# Check if g++ is available
if ! command -v g++ &> /dev/null; then
    echo "❌ Error: g++ compiler not found"
    echo "Please install g++ first:"
    echo "  - Ubuntu/Debian: sudo apt-get install g++"
    echo "  - macOS: xcode-select --install"
    echo "  - Windows: Install MinGW-w64"
    exit 1
fi

echo "✓ Found g++ compiler"
echo ""

# Compile
echo "🔨 Building stock_simulation..."
g++ -std=c++11 -Iinclude -o stock_simulation \
    src/main.cpp \
    src/share.cpp \
    src/market.cpp \
    src/wallet.cpp \
    src/strategy.cpp \
    src/models.cpp \
    src/input_values.cpp \
    src/output_json.cpp

# Check if build succeeded
if [ $? -eq 0 ]; then
    echo "✅ Build successful!"
    echo ""
    echo "To run the simulation:"
    echo "  ./stock_simulation"
    echo ""
    echo "To customize settings, edit input.json"
else
    echo "❌ Build failed"
    exit 1
fi
