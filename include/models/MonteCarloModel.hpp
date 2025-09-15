#ifndef MONTE_CARLO_MODEL_HPP
#define MONTE_CARLO_MODEL_HPP

#include "models/OptionPricingModel.hpp"
#include "domain/Option.hpp"
#include <string>

/**
 * @brief Monte Carlo model implementation for European option pricing
 *
 * This class implements Monte Carlo simulation for pricing European options.
 * It uses geometric Brownian motion to simulate asset price paths.
 */
class MonteCarloModel : public OptionPricingModel
{
public:
    /**
     * @brief Constructor with configurable number of simulations
     * @param numSimulations Number of Monte Carlo simulations (default: 10000)
     */
    MonteCarloModel(int numSimulations = 10000);

    /**
     * @brief Calculate option price using Monte Carlo simulation
     * @param option The option to price
     * @return The theoretical option price
     */
    virtual double calculatePrice(const Option &option) const override;

    /**
     * @brief Get the model name
     * @return "Monte Carlo"
     */
    virtual std::string getModelName() const override;

private:
    int numSimulations_; ///< Number of simulated asset paths
};

#endif // MONTE_CARLO_MODEL_HPP
