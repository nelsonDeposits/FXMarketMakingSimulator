cmake_minimum_required(VERSION 3.16)

project(FXMarketMakingSimulator)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(FXMarketMakingSimulator
            main.cpp
        include/orders/Order.h
        include/orders/OrderFlowSimulator.h
        src/orders/OrderFlowSimulator.cpp
        include/market/Quote.h
        include/execution/MarketMaker.h
        src/execution/MarketMaker.cpp
        include/portfolio/Inventory.h
        include/market/CurrencyPair.h
        include/portfolio/Amount.h
        src/portfolio/Inventory.cpp
        include/market/BrownianMotion.h
        src/market/BrownianMotion.cpp
        include/orders/Trade.h
        include/execution/ExecutionOrderEngine.h
        src/execution/ExecutionOrderEngine.cpp
        include/analytics/PnLCalculator.h
        src/analytics/PnLCalculator.cpp
        include/simulation/MarketSimulator.h
        src/simulation/MarketSimulator.cpp
)

target_include_directories(FXMarketMakingSimulator
PRIVATE
${CMAKE_SOURCE_DIR}/include
)
