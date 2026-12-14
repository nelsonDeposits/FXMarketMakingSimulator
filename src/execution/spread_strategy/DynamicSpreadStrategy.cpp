//
// Created by noslen on 14/12/2026.
//

#include "execution/spread_strategy/DynamicSpreadStrategy.h"

#include <algorithm>


DynamicSpreadStrategy::DynamicSpreadStrategy( double minSprd, double maxSprd, double sensi) {
    minSpread = minSprd;
    maxSpread = maxSprd;
    sensitivity = sensi;
}

double DynamicSpreadStrategy::ComputeSpread(double volatility) const {

    return std::min(maxSpread, minSpread + sensitivity * volatility);
}