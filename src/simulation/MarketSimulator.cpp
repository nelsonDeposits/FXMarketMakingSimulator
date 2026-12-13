//
// Created by noslen on 13/12/2026.
//
#include "../../include/simulation/MarketSimulator.h"


Amount MarketSimulator::RunSimulation(BrownianMotion brownianMotion,
        OrderFlowSimulator orderFlowSimulator,
        Inventory inventory,
        CurrencyPair pair,
        double T,
        double spread){

        std::vector<Order> orders = orderFlowSimulator.SimulateOrderFlow(pair);

        for (Order order : orders) {
                double marketPrice = brownianMotion.SimulateSpot(order.arrivalDate);
                Quote quote = MarketMaker::GetQuote(spread, marketPrice);
                Trade trade = ExecutionOrderEngine::ExecuteOrder(order, quote);
                inventory.UpdateInventory(trade);
        }
        Amount pnl = PnLCalculator::CalculatePnL(inventory, brownianMotion.SimulateSpot(T)); //le pnl est calculé en T

        return pnl;
}