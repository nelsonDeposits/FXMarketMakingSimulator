// Created by noslen on 11/12/2026.


#ifndef FXMARKETMAKINGSIMULATOR_ORDER_H
#define FXMARKETMAKINGSIMULATOR_ORDER_H

#pragma once
#include "../market/CurrencyPair.h"

enum struct OrderDirection {
    BUY,
    SELL
};


struct Order {
    double arrivalDate;
    OrderDirection direction;
    double quantity;
    CurrencyPair currencyPair;
};

#endif //FXMARKETMAKINGSIMULATOR_ORDER_H