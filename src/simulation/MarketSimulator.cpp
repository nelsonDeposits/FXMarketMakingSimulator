//
// Created by noslen on 13/12/2026.
//

#include "../../include/simulation/MarketSimulator.h"

#include <stdexcept>

#include "../../include/analytics/VolatilityEstimator.h"
#include "portfolio/InventoryHedgingModel.h"

std::vector<double> MarketSimulator::GetPriceHistoryUntil( const std::vector<double>& pricePath, double date, double dt) {
        if (pricePath.empty())
                throw std::invalid_argument("La trajectoire est vide");

        if (dt <= 0.0 || date < 0.0)
                throw std::invalid_argument("Date ou dt invalide");

        const std::size_t lastIndex = std::min(
            static_cast<std::size_t>(std::floor(date / dt + 1e-10)),
            pricePath.size() - 1
        );

        return std::vector<double>(pricePath.begin(),pricePath.begin() + lastIndex + 1);
}


SimulationResult MarketSimulator::RunSimulation(const std::vector<double>& prices,
        const std::vector<Order>& orders,
        ClientResponseModel clientResponse,
        MarketMaker marketMaker,
        Inventory inventory,
        InventoryHedgingModel inventoryHedgingModel,
        const double T){

        const int numberSteps = std::max(1, static_cast<int>(10 * T));
        const double dt = T / numberSteps;
        double averageSpread = 0.0;
        int numberOfTrades = 0.0;
        double averageAbsPosition = 0.0;

        for ( Order order : orders) {
                const double orderDate = order.arrivalDate;
                const std::vector<double> observedPrices = GetPriceHistoryUntil(prices, order.arrivalDate, dt);
                const double marketPrice = observedPrices.back();
                const Quote quote = marketMaker.GetQuote(orderDate, marketPrice, VolatilityEstimator::ComputeEWMAVolatility(observedPrices), inventory, T);
                if (clientResponse.AcceptQuote(order, quote, marketPrice)) {
                        averageSpread += quote.ask - quote.bid;
                        Trade trade = ExecutionOrderEngine::ExecuteOrder(order, quote);
                        numberOfTrades++;
                        inventory.UpdateInventory(trade);
                        inventoryHedgingModel.HedgeInventory(marketMaker, inventory, marketPrice);
                        averageAbsPosition += std::abs(inventory.GetPosition().value);

                }

        }


        if (numberOfTrades > 0) {
                averageSpread /= numberOfTrades;
                averageAbsPosition /= numberOfTrades;
        }

        double acceptanceRate = orders.empty() ? 0.0 : static_cast<double>(numberOfTrades) / orders.size();

        Amount pnl = PnLCalculator::CalculatePnL(inventory, prices.back()); //le pnl est calculé en T
        SimulationResult result(pnl, averageSpread, averageAbsPosition, acceptanceRate, numberOfTrades);

        return result;
}