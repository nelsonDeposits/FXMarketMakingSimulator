//
// Created by noslen on 13/12/2026.
//

#ifndef FXMARKETMAKINGSIMULATOR_VOLATILITYESTIMATOR_H
#define FXMARKETMAKINGSIMULATOR_VOLATILITYESTIMATOR_H
#include <vector>

class VolatilityEstimator {
    private:
        static constexpr double alpha = 0.94;
;
    public:
        static std::vector<double> CalculateReturns(const std::vector<double> &prices);


        static double ComputeHistoricVariance(const std::vector<double> &prices);
        static double ComputeEWMAVariance(const std::vector<double> &prices);
        static double ComputeEWMAVolatility(const std::vector<double> &prices);
};
#endif //FXMARKETMAKINGSIMULATOR_VOLATILITYESTIMATOR_H