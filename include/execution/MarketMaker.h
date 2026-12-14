//
// Created by noslen on 12/12/2026.
//

#ifndef FXMARKETMAKINGSIMULATOR_MARKETMAKER_H
#define FXMARKETMAKINGSIMULATOR_MARKETMAKER_H

#include "../market/Quote.h"
#include "spread_strategy/SpreadStrategy.h"

class MarketMaker {

private:
    const SpreadStrategy& spreadStrategy;

public:
    explicit MarketMaker(const SpreadStrategy& strategy);

    Quote GetQuote(double date, double fxPrice, double volatility);
};

#endif //FXMARKETMAKINGSIMULATOR_MARKETMAKER_H