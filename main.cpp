#include <iostream>

#include "execution/spread_strategy/DynamicSpreadStrategy.h"
#include "execution/spread_strategy/FixedSpreadStrategy.h"
#include "include/market/BrownianMotion.h"
#include "include/execution/ExecutionOrderEngine.h"
#include "include/orders/OrderFlowSimulator.h"
#include "include/portfolio/Inventory.h"
#include "include/execution/MarketMaker.h"
#include "include/analytics/PnLCalculator.h"
#include "include/analytics/VolatilityEstimator.h"
#include "include/market/Quote.h"
#include "include/simulation/MarketSimulator.h"

int main() {

    std::random_device rd;
    unsigned int seed = 42;
    double spot = 1.10;
    BrownianMotion brownian = BrownianMotion(spot, 0.0, 0.10, rd());
    double T = 10.0;
    double lambda = 20.0;
    double p = 0.5;
    std::vector<double> quantityLimits{50, 500};
    std::vector<double> prices = brownian.SimulatePath(T);

    auto pair = CurrencyPair(Currency::EUR, Currency::USD);
    OrderFlowSimulator orderFlowSimulator(T, lambda, p, quantityLimits, rd());
    std::vector<Order> orders = orderFlowSimulator.SimulateOrderFlow(pair);

    Inventory inventory(pair);

    FixedSpreadStrategy fixedSpreadStrategy(0.0004);
    DynamicSpreadStrategy dynamicSpreadStrategy(0.0002,0.0020,0.5);


    MarketMaker marketMakerFixedSpread(fixedSpreadStrategy);
    MarketMaker marketMakerDynamicSpread(dynamicSpreadStrategy);


    SimulationResult resultFixedSpread = MarketSimulator::RunSimulation(prices, orders, marketMakerFixedSpread, inventory, T);
    SimulationResult resultDynamicSpread = MarketSimulator::RunSimulation(prices, orders, marketMakerDynamicSpread, inventory, T);


    std::cout << "Hello";
    return 0;
}

