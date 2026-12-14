//
// Created by noslen on 14/12/2026.
//

#ifndef FXMARKETMAKINGSIMULATOR_FIXEDSPREADSTRATEGY_H
#define FXMARKETMAKINGSIMULATOR_FIXEDSPREADSTRATEGY_H

#include "SpreadStrategy.h"

class FixedSpreadStrategy : public SpreadStrategy {
    private:
        double spread;

    public:
        explicit FixedSpreadStrategy(double spread);

        double ComputeSpread(double volatility) const override;
    };
#endif //FXMARKETMAKINGSIMULATOR_FIXEDSPREADSTRATEGY_H