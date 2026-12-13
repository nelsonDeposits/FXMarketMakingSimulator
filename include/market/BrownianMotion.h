//
// Created by noslen on 12/12/2026.
//

#ifndef FXMARKETMAKINGSIMULATOR_BROWNIANMOTION_H
#define FXMARKETMAKINGSIMULATOR_BROWNIANMOTION_H
#include <vector>
#include <random>

class BrownianMotion {

private:
    double initialSpot;
    double drift;
    double volatility;
    std::mt19937 generator;
    std::normal_distribution<double> normalDistribution;

public:

    BrownianMotion(double spot, double mu, double sigma, unsigned int seed);

    double SimulateSpot(double t);
    std::vector<double> SimulatePath(double maturity, int numberSteps);


};
#endif //FXMARKETMAKINGSIMULATOR_BROWNIANMOTION_H