//
// Created by noslen on 15/12/2026.
//

#ifndef FXMARKETMAKINGSIMULATOR_CLIENTRESPONSEMODEL_H
#define FXMARKETMAKINGSIMULATOR_CLIENTRESPONSEMODEL_H
#include <random>

#include "market/Quote.h"
#include "orders/Order.h"

class ClientResponseModel {
    private:
        double clientSensitivity;
        std::mt19937 generator;
        std::uniform_real_distribution<> uniformDistribution;

    public:
        ClientResponseModel(double clientSensitivity,  unsigned int seed);
        double ComputeAcceptanceProbability(const Order &order, const Quote &quote, const double marketPrice);
        bool AcceptQuote(const Order &order, const Quote &quote, const double marketPrice);

};
#endif //FXMARKETMAKINGSIMULATOR_CLIENTRESPONSEMODEL_H