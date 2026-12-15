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
#include "portfolio/InventoryHedgingModel.h"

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


    double hedgingPositionRate = 0.1;
    double hedgingCost = 0.0001;

    InventoryHedgingModel inventoryHedgingModel(hedgingCost);

    MarketMaker marketMakerFixedSpread(fixedSpreadStrategy, 0.0, hedgingPositionRate);
    MarketMaker marketMakerDynamicSpread(dynamicSpreadStrategy, 0.0, hedgingPositionRate);
    MarketMaker marketMakerDynamicSpread_V3_1(dynamicSpreadStrategy, 0.001, hedgingPositionRate);
    MarketMaker marketMakerDynamicSpread_V3_2(dynamicSpreadStrategy, 0.01, hedgingPositionRate);
    MarketMaker marketMakerDynamicSpread_V3_3(dynamicSpreadStrategy, 0.1, hedgingPositionRate);
    MarketMaker marketMakerDynamicSpread_V3_4(dynamicSpreadStrategy, 1, hedgingPositionRate);

    ClientResponseModel clientResponse(1000, seed);


    SimulationResult resultFixedSpread = MarketSimulator::RunSimulation(prices, orders, clientResponse, marketMakerFixedSpread, inventory, inventoryHedgingModel, T);
    SimulationResult resultDynamicSpread = MarketSimulator::RunSimulation(prices, orders, clientResponse, marketMakerDynamicSpread, inventory, inventoryHedgingModel, T);
    SimulationResult resultDynamicSpread_V3_1 = MarketSimulator::RunSimulation(prices, orders, clientResponse, marketMakerDynamicSpread_V3_1, inventory, inventoryHedgingModel, T);
    SimulationResult resultDynamicSpread_V3_2 = MarketSimulator::RunSimulation(prices, orders, clientResponse, marketMakerDynamicSpread_V3_2, inventory, inventoryHedgingModel, T);
    SimulationResult resultDynamicSpread_V3_3 = MarketSimulator::RunSimulation(prices, orders, clientResponse, marketMakerDynamicSpread_V3_3, inventory, inventoryHedgingModel, T);
    SimulationResult resultDynamicSpread_V3_4 = MarketSimulator::RunSimulation(prices, orders, clientResponse, marketMakerDynamicSpread_V3_4, inventory, inventoryHedgingModel, T);


    std::cout << "Hello";
    return 0;
}

