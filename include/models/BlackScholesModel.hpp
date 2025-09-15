#ifndef BLACK_SCHOLES_MODEL_HPP
#define BLACK_SCHOLES_MODEL_HPP

#include "domain/Option.hpp"
#include "models/OptionPricingModel.hpp"
#include "domain/Greeks.hpp"
#include "util/MathHelpers.hpp"
#include <string>

/**
 * @brief Black-Scholes model implementation for European option pricing
 *
 * This class implements the Black-Scholes analytical formula for pricing
 * European call and put options. It also provides analytical Greeks calculations.
 */
class BlackScholesModel : public OptionPricingModel
{
public:
    BlackScholesModel();

    /**
     * @brief Calculate option price using Black-Scholes formula
     * @param option The option to price
     * @return The theoretical option price
     */
    virtual double calculatePrice(const Option &option) const override;

    /**
     * @brief Calculate Greeks using analytical formulas
     * @param option The option to analyze
     * @return Greeks structure with analytical values
     */
    virtual Greeks calculateGreeks(const Option &option) const override;

    /**
     * @brief Get the model name
     * @return "Black-Scholes"
     */
    virtual std::string getModelName() const override;

private:
    /**
     * @brief Calculate d1 parameter for Black-Scholes formula
     * @param option The option parameters
     * @return d1 value
     */
    double calculateD1(const Option &option) const;

    /**
     * @brief Calculate d2 parameter for Black-Scholes formula
     * @param option The option parameters
     * @return d2 value
     */
    double calculateD2(const Option &option) const;
};

#endif // BLACK_SCHOLES_MODEL_HPP
