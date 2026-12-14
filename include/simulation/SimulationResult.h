//
// Created by noslen on 14/12/2026.
//

#ifndef FXMARKETMAKINGSIMULATOR_SIMULATIONRESULT_H
#define FXMARKETMAKINGSIMULATOR_SIMULATIONRESULT_H
#include "portfolio/Amount.h"

struct SimulationResult {
    Amount pnl;
    double averageSpread = 0.0;
    /*double averageAbsInventory = 0.0;
    double maxAbsInventory = 0.0;*/
    int numberOfTrades = 0;
};
#endif //FXMARKETMAKINGSIMULATOR_SIMULATIONRESULT_H