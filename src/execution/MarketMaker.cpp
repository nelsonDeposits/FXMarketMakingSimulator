//
// Created by noslen on 12/12/2026.
//

#include "../../include/execution/MarketMaker.h"

#include <cmath>

MarketMaker::MarketMaker(const SpreadStrategy& strategy, double gamma, double hedgingRate)
    : spreadStrategy(strategy), riskAversion(gamma), positionHedgingRate(hedgingRate) {}

const double MarketMaker::GetPositionHedgingRate() const {
    return positionHedgingRate;
}

double MarketMaker::GetReservedPrice(double date, double marketPrice, double volatility, Inventory inventory, double maturity) {
    double reservedPrice = marketPrice - inventory.GetPosition().value * riskAversion * std::pow(volatility,2) * (maturity - date);
    return reservedPrice;
}

Quote MarketMaker::GetQuote(double date, double marketPrice, double volatility, Inventory inventory, double maturity) {
    double spread = spreadStrategy.ComputeSpread(volatility);
    double reservedPrice = GetReservedPrice(date, marketPrice, volatility, inventory, maturity);
    double bid = reservedPrice - spread / 2.0;
    double ask = reservedPrice + spread / 2.0;

    return Quote(date, ask, bid);
}