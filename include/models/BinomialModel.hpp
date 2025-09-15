#ifndef BINOMIAL_MODEL_HPP
#define BINOMIAL_MODEL_HPP

#include "models/OptionPricingModel.hpp"
#include "domain/Option.hpp"
#include <string>

/**
 * @brief Binomial model implementation for European option pricing
 *
 * This class implements the binomial tree model for pricing European options.
 * It uses a discrete-time approach with dynamic programming for efficiency.
 */
class BinomialModel : public OptionPricingModel
{
public:
    BinomialModel();

    /**
     * @brief Calculate option price using binomial tree
     * @param option The option to price
     * @return The theoretical option price
     */
    virtual double calculatePrice(const Option &option) const override;

    /**
     * @brief Get the model name
     * @return "Binomial"
     */
    virtual std::string getModelName() const override;
};

#endif // BINOMIAL_MODEL_HPP
