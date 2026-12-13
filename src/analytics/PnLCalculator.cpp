//
// Created by noslen on 13/12/2026.
//
#include "../../include/analytics/PnLCalculator.h"

Amount PnLCalculator::CalculatePnL(Inventory inventory, double fxPrice) {
    return Amount(inventory.GetCash().value + inventory.GetPosition().value*fxPrice, inventory.GetCash().currency);
}
