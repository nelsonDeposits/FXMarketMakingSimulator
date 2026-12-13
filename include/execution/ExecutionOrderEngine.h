//
// Created by noslen on 12/12/2026.
//

#ifndef FXMARKETMAKINGSIMULATOR_EXECUTIONORDERENGINE_H
#define FXMARKETMAKINGSIMULATOR_EXECUTIONORDERENGINE_H

#include "../orders/Trade.h"
#include "../market/Quote.h"

class ExecutionOrderEngine {
    public:
        static Trade ExecuteOrder(const Order &order, Quote quote);
};
#endif //FXMARKETMAKINGSIMULATOR_EXECUTIONORDERENGINE_H