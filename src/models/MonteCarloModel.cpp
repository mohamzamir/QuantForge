#include "models/MonteCarloModel.hpp"
#include <cmath>
#include <random>
#include <algorithm>
#include <iostream>

MonteCarloModel::MonteCarloModel(int numSimulations) : numSimulations_(numSimulations) {}

// Slower implementation
// double MonteCarloModel::calculatePrice(const Option& option) const {
//     std::default_random_engine generator;
//     std::normal_distribution<double> distribution(0.0, 1.0);

//     double S = option.getSpotPrice();
//     double K = option.getStrikePrice();
//     double T = option.getTimeToMaturity();
//     double r = option.getRiskFreeRate();
//     double sigma = option.getVolatility();

//     double sumPayoff = 0.0;
//     for (int i = 0; i < numSimulations_; ++i) {
//         double Z = distribution(generator); // Random draw from a standard normal distribution
//         double St = S * exp((r - 0.5 * sigma * sigma) * T + sigma * sqrt(T) * Z); // Simulated asset price at maturity
//         double payoff = std::max(St - K, 0.0); // Payoff for a call option
//         sumPayoff += payoff;
//     }

//     double optionPrice = exp(-r * T) * (sumPayoff / numSimulations_); // Discounted average payoff
//     return optionPrice;
// }

double MonteCarloModel::calculatePrice(const Option &option) const
{
    std::default_random_engine generator;
    std::normal_distribution<double> distribution(0.0, 1.0);

    double S = option.getSpotPrice();
    double K = option.getStrikePrice();
    double T = option.getTimeToMaturity();
    double r = option.getRiskFreeRate();
    double sigma = option.getVolatility();
    std::string optionType = option.getType();

    double sumPayoff = 0.0;

    // Precomputing repeated terms for efficiency
    double drift = exp((r - 0.5 * sigma * sigma) * T);
    double vol = sigma * sqrt(T);

    for (int i = 0; i < numSimulations_; ++i)
    {
        double Z = distribution(generator);   // Random draw from standard normal
        double St = S * drift * exp(vol * Z); // Simulated asset price at maturity

        double payoff = 0.0;
        if (optionType == "call")
        {
            payoff = std::max(St - K, 0.0);
        }
        else if (optionType == "put")
        {
            payoff = std::max(K - St, 0.0);
        }
        else
        {
            // Handle invalid option type gracefully
            std::cerr << "Warning: Invalid option type '" << optionType
                      << "' in Monte Carlo simulation. Using call option payoff." << std::endl;
            payoff = std::max(St - K, 0.0);
        }

        sumPayoff += payoff;
    }

    double optionPrice = exp(-r * T) * (sumPayoff / numSimulations_); // Discounted average payoff
    return optionPrice;
}

std::string MonteCarloModel::getModelName() const
{
    return "Monte Carlo";
}