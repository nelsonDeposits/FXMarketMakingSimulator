//
// Created by noslen on 15/12/2026.
//

#include "portfolio/InventoryHedgingModel.h"

#include <cmath>

InventoryHedgingModel::InventoryHedgingModel(double costRate) {
    hedgingCostRate = costRate;
}

Amount InventoryHedgingModel::ComputePositionToHedge(MarketMaker& marketMaker, Inventory& inventory) {
    return Amount(- marketMaker.GetPositionHedgingRate() * inventory.GetPosition().value, inventory.GetPosition().currency);
}

void InventoryHedgingModel::HedgeInventory(MarketMaker& marketMaker, Inventory& inventory, double marketPrice) {
    const Amount hedge = ComputePositionToHedge(marketMaker, inventory);
    inventory.position.value += hedge.value;
    inventory.cash.value -= hedge.value * marketPrice + hedgingCostRate * std::abs(hedge.value);

}




