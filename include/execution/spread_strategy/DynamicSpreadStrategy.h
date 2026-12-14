//
// Created by noslen on 14/12/2026.
//

#ifndef FXMARKETMAKINGSIMULATOR_DYNAMICSPREADSTRATEGY_H
#define FXMARKETMAKINGSIMULATOR_DYNAMICSPREADSTRATEGY_H
#include "SpreadStrategy.h"

class DynamicSpreadStrategy : public SpreadStrategy {
private:
    double minSpread;
    double maxSpread;
    double sensitivity;

public:
    DynamicSpreadStrategy(
        double minSpread,
        double maxSpread,
        double sensitivity
    );

    double ComputeSpread(double volatility) const override;
};
#endif //FXMARKETMAKINGSIMULATOR_DYNAMICSPREADSTRATEGY_H