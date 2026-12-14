//
// Created by noslen on 14/12/2026.
//

#ifndef FXMARKETMAKINGSIMULATOR_SPREADSTRATEGY_H
#define FXMARKETMAKINGSIMULATOR_SPREADSTRATEGY_H
class SpreadStrategy {
public:
    virtual double ComputeSpread(double volatility) const = 0;

    virtual ~SpreadStrategy() = default;
};
#endif //FXMARKETMAKINGSIMULATOR_SPREADSTRATEGY_H