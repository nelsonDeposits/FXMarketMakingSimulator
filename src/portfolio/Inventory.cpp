//
// Created by noslen on 12/12/2026.
//
#include "../../include/portfolio/Inventory.h"


Inventory::Inventory(const CurrencyPair pair) {
    cash = Amount(0.0, pair.quoteCurrency);
    position = Amount(0.0, pair.baseCurrency);
}

const Amount& Inventory::GetCash() const {
    return cash;
}

const Amount& Inventory::GetPosition() const {
    return position;
}


void Inventory::UpdateInventory(const Trade &trade){
    if (trade.direction == OrderDirection::SELL) {
        position = Amount(position.value - trade.quantity, position.currency);
        cash = Amount(cash.value + trade.quantity*trade.executedPrice, cash.currency);
    }
    else if (trade.direction == OrderDirection::BUY) {
        position = Amount(position.value + trade.quantity, position.currency);
        cash = Amount(cash.value - trade.quantity*trade.executedPrice, cash.currency);

    }
}
