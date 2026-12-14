//
// Created by noslen on 14/12/2026.
//


#include "execution/spread_strategy/FixedSpreadStrategy.h"

FixedSpreadStrategy::FixedSpreadStrategy(double sprd) {
    spread = sprd;
}

double FixedSpreadStrategy::ComputeSpread(double volatility) const {
    return spread;
}