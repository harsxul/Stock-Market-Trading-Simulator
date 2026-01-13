cmake_minimum_required(VERSION 3.10)
project(StockSimulation)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED True)

include_directories(include)

set(SOURCES
    src/main.cpp
    src/share.cpp
    src/market.cpp
    src/wallet.cpp
    src/strategy.cpp
    src/models.cpp
    src/input_values.cpp
    src/output_json.cpp
)

add_executable(stock_simulation ${SOURCES})
