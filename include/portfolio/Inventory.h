//
// Created by noslen on 12/12/2026.
//

#ifndef FXMARKETMAKINGSIMULATOR_INVENTORY_H
#define FXMARKETMAKINGSIMULATOR_INVENTORY_H

#include "Amount.h"
#include "../orders/Trade.h"


class Inventory {
    private:
        Amount cash{};
        Amount position{};

    public:
        Inventory(CurrencyPair pair);
        void UpdateInventory(const Trade &trade);

        const Amount& GetCash() const;
        const Amount& GetPosition() const;
};




#endif //FXMARKETMAKINGSIMULATOR_INVENTORY_H