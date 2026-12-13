//
// Created by noslen on 12/12/2026.
//

#include "../../include/market/BrownianMotion.h"

#include <stdexcept>

BrownianMotion::BrownianMotion(const double spot, const double mu, const double sigma, const unsigned int seed) {
    initialSpot = spot;
    drift = mu;
    volatility = sigma;
    generator.seed(seed);
    normalDistribution = std::normal_distribution<double>(0.0, 1.0);
}

double BrownianMotion::SimulateSpot(const double t) {
    if (t < 0.0)
        throw std::invalid_argument("t doit être positif");
    double Z = normalDistribution(generator);
    return initialSpot * std::exp((drift - 0.5 * volatility * volatility) * t + volatility * std::sqrt(t) * Z);
}
std::vector<double> BrownianMotion::SimulatePath(const double T, const int numberSteps)
{
    if (T <= 0.0 || numberSteps <= 0)
        throw std::invalid_argument("T et numberSteps doivent être strictement positifs");

    const double dt = T / numberSteps;
    std::vector<double> prices;
    prices.reserve(numberSteps + 1);

    double spot = initialSpot;
    prices.push_back(spot);

    for (int i = 0; i < numberSteps; ++i)
    {
        double Z = normalDistribution(generator);
        double exponent = (drift - 0.5 * volatility * volatility) * dt
                        + volatility * std::sqrt(dt) * Z;
        spot *= std::exp(exponent);
        prices.push_back(spot);
    }

    return prices;
}
