//
// Created by noslen on 12/12/2026.
//

#ifndef FXMARKETMAKINGSIMULATOR_CURRENCYPAIR_H
#define FXMARKETMAKINGSIMULATOR_CURRENCYPAIR_H

enum struct Currency {
    EUR,
    USD,
    GBP
};

struct CurrencyPair {
    Currency baseCurrency;
    Currency quoteCurrency;
};

#endif //FXMARKETMAKINGSIMULATOR_CURRENCYPAIR_H
