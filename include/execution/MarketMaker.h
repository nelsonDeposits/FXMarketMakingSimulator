//
// Created by noslen on 12/12/2026.
//

#ifndef FXMARKETMAKINGSIMULATOR_MARKETMAKER_H
#define FXMARKETMAKINGSIMULATOR_MARKETMAKER_H

#include "../market/Quote.h"

class MarketMaker {
    public:
        static Quote GetQuote(double spread, double fxPrice);
};

#endif //FXMARKETMAKINGSIMULATOR_MARKETMAKER_H