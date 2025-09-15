#ifndef OPTION_PRICING_MODEL_HPP
#define OPTION_PRICING_MODEL_HPP

#include "domain/Option.hpp"
#include "domain/Greeks.hpp"

/**
 * @brief Abstract base class for option pricing models
 *
 * This interface defines the contract that all pricing models must implement.
 * It provides methods for calculating option prices and Greeks (sensitivities).
 */
class OptionPricingModel
{
public:
    virtual ~OptionPricingModel() = default;

    /**
     * @brief Calculate the theoretical price of an option
     * @param option The option to price
     * @return The calculated option price
     */
    virtual double calculatePrice(const Option &option) const = 0;

    /**
     * @brief Calculate the Greeks (sensitivities) for an option
     * @param option The option to analyze
     * @return Greeks structure containing Delta, Gamma, Theta, Vega, and Rho
     */
    virtual Greeks calculateGreeks(const Option &option) const
    {
        // Default implementation using finite differences
        return calculateGreeksFiniteDifference(option);
    }

    /**
     * @brief Get the name of the pricing model
     * @return String identifier for the model
     */
    virtual std::string getModelName() const = 0;

protected:
    /**
     * @brief Calculate Greeks using finite difference approximation
     * @param option The option to analyze
     * @return Greeks structure
     */
    Greeks calculateGreeksFiniteDifference(const Option &option) const;
};

#endif // OPTION_PRICING_MODEL_HPP
