#include <iostream>

#include "include/market/BrownianMotion.h"
#include "include/execution/ExecutionOrderEngine.h"
#include "include/orders/OrderFlowSimulator.h"
#include "include/portfolio/Inventory.h"
#include "include/execution/MarketMaker.h"
#include "include/analytics/PnLCalculator.h"
#include "include/market/Quote.h"
#include "include/simulation/MarketSimulator.h"

int main() {

    std::random_device rd;
    unsigned int seed = 42;
    double spot = 1.10;
    BrownianMotion brownian = BrownianMotion(spot, 0.0, 0.10, seed);
    double T = 10.0;
    double lambda = 2.0;
    double p = 0.5;
    std::vector<double> quantityLimits{50, 500};

    auto pair = CurrencyPair(Currency::EUR, Currency::USD);
    OrderFlowSimulator orderFlowSimulator(T, lambda, p, quantityLimits, rd());
    std::vector<Order> orders = orderFlowSimulator.SimulateOrderFlow(pair);

    double spread = 0.002;
    Inventory inventory(pair);


    Amount pnl = MarketSimulator::RunSimulation(brownian, orderFlowSimulator,
                    inventory, pair, T, spread);

    std::cout << "Hello";
    return 0;
}

