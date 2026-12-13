//
// Created by noslen on 13/12/2026.
//

#ifndef FXMARKETMAKINGSIMULATOR_MARKETSIMULATOR_H
#define FXMARKETMAKINGSIMULATOR_MARKETSIMULATOR_H

#include "market/BrownianMotion.h"
#include "orders/OrderFlowSimulator.h"
#include "execution/MarketMaker.h"
#include "execution/ExecutionOrderEngine.h"
#include "portfolio/Inventory.h"
#include "analytics/PnLCalculator.h"
#include "market/CurrencyPair.h"

class MarketSimulator {

public:

    static Amount RunSimulation(BrownianMotion brownianMotion,
        OrderFlowSimulator orderFlowSimulator,
        Inventory inventory,
        CurrencyPair pair,
        double T,
        double spread
    );
};

#endif //INGSIMULATOR_MARKETSIMULATOR_H