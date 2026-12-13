//
// Created by noslen on 12/12/2026.
//

#ifndef FXMARKETMAKINGSIMULATOR_PNLCALCULATOR_H
#define FXMARKETMAKINGSIMULATOR_PNLCALCULATOR_H

#include "../portfolio/Inventory.h"

class PnLCalculator {
public:
    static Amount CalculatePnL(Inventory inventory, double fxPrice);
};
#endif //FXMARKETMAKINGSIMULATOR_PNLCALCULATOR_H