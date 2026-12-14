//
// Created by noslen on 13/12/2026.
//

#ifndef FXMARKETMAKINGSIMULATOR_MARKETSIMULATOR_H
#define FXMARKETMAKINGSIMULATOR_MARKETSIMULATOR_H

#include "SimulationResult.h"
#include "market/BrownianMotion.h"
#include "orders/OrderFlowSimulator.h"
#include "execution/MarketMaker.h"
#include "execution/ExecutionOrderEngine.h"
#include "portfolio/Inventory.h"
#include "analytics/PnLCalculator.h"
#include "market/CurrencyPair.h"

class MarketSimulator {
private:
    static std::vector<double> GetPriceHistoryUntil(
        const std::vector<double>& pricePath,
        double date,
        double dt
    );
public:

    static SimulationResult RunSimulation(const std::vector<double> &prices,
                                          const std::vector<Order> &orders,
                                          MarketMaker marketMaker,
                                          Inventory inventory,
                                          double T
    );
};

#endif //INGSIMULATOR_MARKETSIMULATOR_H