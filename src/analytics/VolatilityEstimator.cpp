//
// Created by noslen on 13/12/2026.
//

#include "../../include/analytics/VolatilityEstimator.h"

#include <cmath>
#include <numeric>


std::vector<double> VolatilityEstimator::CalculateReturns(const std::vector<double> &prices) {
    std::vector<double> returns;
    returns.reserve(prices.size()-1);

    for (int i=1; i<prices.size(); i++) {
        returns.push_back(std::log(prices[i]/prices[i-1]));
    }
    return returns;
}


double VolatilityEstimator::ComputeHistoricVariance(const std::vector<double> &prices) {
    double variance = 0.0;
    std::vector<double> returns = CalculateReturns(prices);

    const double n = static_cast<double>(returns.size());
    if (n < 2)
        return 0.0;

    const double meanReturn = std::accumulate(returns.begin(), returns.end(), 0.0) / n;

    for (double r : returns) {
        variance += std::pow((r - meanReturn), 2);
    }
    variance /= n - 1;

    return variance;
}

double VolatilityEstimator::ComputeEWMAVariance(const std::vector<double> &prices) {

    double estimatedVariance = ComputeHistoricVariance(prices); // v1 = historicVolatility
    std::vector<double> returns = CalculateReturns(prices);

    for (double r : returns) {
        estimatedVariance = alpha*estimatedVariance + (1-alpha)*std::pow(r, 2);
    }
    return estimatedVariance;

}

double VolatilityEstimator::ComputeEWMAVolatility(const std::vector<double> &prices) {
    return std::sqrt(ComputeEWMAVariance(prices));
}