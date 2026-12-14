//
// Created by noslen on 12/12/2026.
//

#include "../../include/execution/MarketMaker.h"

MarketMaker::MarketMaker(const SpreadStrategy& strategy): spreadStrategy(strategy) {}

Quote MarketMaker::GetQuote(double date, double fxPrice, double volatility) {
    double spread = spreadStrategy.ComputeSpread(volatility);

    double bid = fxPrice - spread / 2.0;
    double ask = fxPrice + spread / 2.0;

    return Quote(date, ask, bid);
}