//
// Created by noslen on 15/12/2026.
//

#ifndef FXMARKETMAKINGSIMULATOR_INVENTORYHEDGINGMODEL_H
#define FXMARKETMAKINGSIMULATOR_INVENTORYHEDGINGMODEL_H
#include "execution/MarketMaker.h"

class InventoryHedgingModel {
    private:
        double hedgingCostRate;
    public:
        InventoryHedgingModel(double cost);

        Amount ComputePositionToHedge(MarketMaker& marketMaker, Inventory& inventory);

        void HedgeInventory(MarketMaker& marketMaker, Inventory& inventory, double marketPrice);
};
#endif //FXMARKETMAKINGSIMULATOR_INVENTORYHEDGINGMODEL_H