//
// Created by noslen on 15/12/2026.
//

#include "execution/ClientResponseModel.h"

ClientResponseModel::ClientResponseModel(const double sensitivity, const unsigned int seed) {
    clientSensitivity = sensitivity;
    generator.seed(seed);
    uniformDistribution = std::uniform_real_distribution<double>(0.0, 1.0);
}

double ClientResponseModel::ComputeAcceptanceProbability(const Order &order, const Quote &quote, const double marketPrice) {
    double delta;
    if (order.direction == OrderDirection::BUY) {
        delta = quote.ask - marketPrice;
    }
    else if (order.direction == OrderDirection::SELL) {
        delta =  marketPrice - quote.bid;
    }
    return std::exp(-clientSensitivity * std::max(0.0, delta));
}

bool ClientResponseModel::AcceptQuote(const Order &order, const Quote &quote, const double marketPrice) {
    double acceptanceProbability = ComputeAcceptanceProbability(order, quote, marketPrice);
    return acceptanceProbability > uniformDistribution(generator);

}
