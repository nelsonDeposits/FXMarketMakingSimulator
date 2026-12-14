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
        include/analytics/VolatilityEstimator.h
        src/analytics/VolatilityEstimator.cpp
        include/execution/spread_strategy/SpreadStrategy.h
        include/execution/spread_strategy/FixedSpreadStrategy.h
        include/execution/spread_strategy/DynamicSpreadStrategy.h
        src/execution/spread_strategy/FixedSpreadStrategy.cpp
        src/execution/spread_strategy/DynamicSpreadStrategy.cpp
        include/simulation/SimulationResult.h
        #src/test/V2Tests.cpp
)

target_include_directories(FXMarketMakingSimulator
PRIVATE
${CMAKE_SOURCE_DIR}/include
)



enable_testing()

find_package(GTest REQUIRED)

add_executable(V2Tests
        src/test/V2Tests.cpp
        src/analytics/VolatilityEstimator.cpp
        src/execution/MarketMaker.cpp
)

target_include_directories(V2Tests
        PRIVATE
        ${CMAKE_SOURCE_DIR}/include
)

target_link_libraries(V2Tests
        PRIVATE
        GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(V2Tests)