//
// Created by noslen on 11/12/2026.
//
#include <iostream>

#include "../../include/orders/OrderFlowSimulator.h"

OrderFlowSimulator::OrderFlowSimulator(const double maturity, const double lambda, const double directionProbability, const std::vector<double>& qtyLimits, const unsigned int seed) {
    T = maturity;
    orderArrivalRate = lambda;
    p = directionProbability;
    quantityLimits = qtyLimits;
    generator.seed(seed);
    exponentialDistribution = std::exponential_distribution<double>(lambda);
    bernoulliDistribution = std::bernoulli_distribution(p);
    uniformRealDistribution = std::uniform_real_distribution<double>(quantityLimits.at(0), quantityLimits.at(1));


}

std::vector<Order> OrderFlowSimulator::SimulateOrderFlow(const CurrencyPair currency_pair) {

    std::vector<Order> orders;
    double date = 0.0;

    while (true) {
        date = date + exponentialDistribution(generator);
        if (date > T)
            break;

        if (date > T/2) {
            const OrderDirection direction = bernoulliDistribution(generator) ? OrderDirection::BUY : OrderDirection::SELL;
            const double quantity = uniformRealDistribution(generator);
            orders.push_back(Order(date, direction, quantity,currency_pair));
        }

    }

    return orders;
}