#ifndef FINITE_DIFFERENCE_MODEL_HPP
#define FINITE_DIFFERENCE_MODEL_HPP

#include "models/OptionPricingModel.hpp"
#include "domain/Option.hpp"
#include <string>

/**
 * @brief Finite Difference model implementation for European option pricing
 *
 * This class implements finite difference methods to solve the Black-Scholes PDE
 * numerically for pricing European options.
 */
class FiniteDifferenceModel : public OptionPricingModel
{
public:
    /**
     * @brief Constructor with configurable grid parameters
     * @param timeSteps Number of time steps in the grid (default: 200)
     * @param assetSteps Number of asset price steps in the grid (default: 200)
     */
    FiniteDifferenceModel(int timeSteps = 200, int assetSteps = 200);

    /**
     * @brief Calculate option price using finite difference method
     * @param option The option to price
     * @return The theoretical option price
     */
    virtual double calculatePrice(const Option &option) const override;

    /**
     * @brief Get the model name
     * @return "Finite Difference"
     */
    virtual std::string getModelName() const override;

private:
    int timeSteps_;  ///< Number of time steps in the grid
    int assetSteps_; ///< Number of asset price steps in the grid
};

#endif // FINITE_DIFFERENCE_MODEL_HPP
