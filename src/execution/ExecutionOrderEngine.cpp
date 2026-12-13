//
// Created by noslen on 12/12/2026.
//

#include "../../include/execution/ExecutionOrderEngine.h"

Trade ExecutionOrderEngine::ExecuteOrder(const Order &order, const Quote quote) {
    if (order.direction == OrderDirection::BUY) {
        return Trade(OrderDirection::SELL, order.quantity, quote.ask);
        //the trade is an executed order by the MM and an order is from a client.
    }
    return Trade(OrderDirection::BUY, order.quantity, quote.bid);
}