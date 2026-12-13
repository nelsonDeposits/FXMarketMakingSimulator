//
// Created by noslen on 11/12/2026.
//

#ifndef FXMARKETMAKINGSIMULATOR_ORDERFLOWSIMULATOR_H
#define FXMARKETMAKINGSIMULATOR_ORDERFLOWSIMULATOR_H

#include <random>
#include "Order.h"

class OrderFlowSimulator {
    private:
        double T;
        double orderArrivalRate;
        std::vector<double> quantityLimits;
        double p;
        std::mt19937 generator;
        std::exponential_distribution<double> exponentialDistribution;
        std::bernoulli_distribution bernoulliDistribution;
        std::uniform_real_distribution<double> uniformRealDistribution;

    public:


        OrderFlowSimulator(double maturity, double lambda, double directionProbability,
                           const std::vector<double> &qtyLimits,
                           unsigned int seed);

        std::vector<Order> SimulateOrderFlow(CurrencyPair currency_pair);


};



#endif