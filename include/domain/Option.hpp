#ifndef OPTION_HPP
#define OPTION_HPP

#include <string>
#include <stdexcept>

/**
 * @brief Represents a European option with validation and error handling
 *
 * This class encapsulates all the parameters needed for option pricing:
 * - Spot price (current asset price)
 * - Strike price (exercise price)
 * - Risk-free interest rate
 * - Volatility (annualized)
 * - Time to maturity (in years)
 * - Option type (call or put)
 */
class Option
{
public:
    /**
     * @brief Constructor with parameter validation
     * @param spotPrice Current asset price (must be positive)
     * @param strikePrice Exercise price (must be positive)
     * @param riskFreeRate Annual risk-free interest rate
     * @param volatility Annualized volatility (must be positive)
     * @param timeToMaturity Time to expiration in years (must be positive)
     * @param type Option type ("call" or "put")
     * @throws std::invalid_argument if any parameter is invalid
     */
    Option(double spotPrice, double strikePrice, double riskFreeRate,
           double volatility, double timeToMaturity, const std::string &type);

    // Destructor
    virtual ~Option() = default;

    // Getter methods for option properties
    double getSpotPrice() const;
    double getStrikePrice() const;
    double getRiskFreeRate() const;
    double getVolatility() const;
    double getTimeToMaturity() const;
    std::string getType() const;

    /**
     * @brief Check if the option is a call option
     * @return true if call option, false otherwise
     */
    bool isCall() const;

    /**
     * @brief Check if the option is a put option
     * @return true if put option, false otherwise
     */
    bool isPut() const;

    /**
     * @brief Calculate intrinsic value of the option
     * @return Intrinsic value (max(0, S-K) for call, max(0, K-S) for put)
     */
    double getIntrinsicValue() const;

private:
    /**
     * @brief Validate all option parameters
     * @throws std::invalid_argument if validation fails
     */
    void validateParameters() const;

    /**
     * @brief Normalize option type string (convert to lowercase)
     * @param type Input option type string
     * @return Normalized option type
     */
    static std::string normalizeOptionType(const std::string &type);

protected:
    double spotPrice_;      ///< Current asset price
    double strikePrice_;    ///< Exercise price
    double riskFreeRate_;   ///< Risk-free interest rate
    double volatility_;     ///< Annualized volatility
    double timeToMaturity_; ///< Time to expiration in years
    std::string type_;      ///< Option type ("call" or "put")
};

#endif // OPTION_HPP
