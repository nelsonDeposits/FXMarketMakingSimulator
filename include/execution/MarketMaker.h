//
// Created by noslen on 12/12/2026.
//

#ifndef FXMARKETMAKINGSIMULATOR_MARKETMAKER_H
#define FXMARKETMAKINGSIMULATOR_MARKETMAKER_H

#include "../market/Quote.h"
#include "portfolio/Inventory.h"
#include "spread_strategy/SpreadStrategy.h"

class MarketMaker {

private:
    const SpreadStrategy& spreadStrategy;
    double riskAversion;

public:
    explicit MarketMaker(const SpreadStrategy& strategy, double gamma);

    double GetReservedPrice(double date, double marketPrice, double volatility, Inventory inventory, double maturity);

    Quote GetQuote(double date, double marketPrice, double volatility, Inventory inventory, double maturity);
};

#endif //FXMARKETMAKINGSIMULATOR_MARKETMAKER_H