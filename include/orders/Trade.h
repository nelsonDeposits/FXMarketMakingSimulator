//
// Created by noslen on 12/12/2026.
//

#ifndef FXMARKETMAKINGSIMULATOR_TRADE_H
#define FXMARKETMAKINGSIMULATOR_TRADE_H
#include "Order.h"

struct Trade {
    double date;
    OrderDirection direction;
    double quantity;
    double executedPrice;
};
#endif //FXMARKETMAKINGSIMULATOR_TRADE_H