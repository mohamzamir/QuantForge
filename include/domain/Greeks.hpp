#ifndef GREEKS_HPP
#define GREEKS_HPP

/**
 * @brief Structure to hold option Greeks (sensitivities)
 *
 * Greeks measure the sensitivity of option prices to changes in various parameters:
 * - Delta: Sensitivity to underlying asset price changes
 * - Gamma: Sensitivity of Delta to underlying asset price changes
 * - Theta: Sensitivity to time decay
 * - Vega: Sensitivity to volatility changes
 * - Rho: Sensitivity to interest rate changes
 */
struct Greeks
{
    double delta; ///< Price sensitivity to underlying asset price (∂V/∂S)
    double gamma; ///< Delta sensitivity to underlying asset price (∂²V/∂S²)
    double theta; ///< Price sensitivity to time decay (∂V/∂t)
    double vega;  ///< Price sensitivity to volatility (∂V/∂σ)
    double rho;   ///< Price sensitivity to interest rate (∂V/∂r)

    /**
     * @brief Default constructor initializing all Greeks to zero
     */
    Greeks() : delta(0.0), gamma(0.0), theta(0.0), vega(0.0), rho(0.0) {}

    /**
     * @brief Constructor with all Greeks values
     * @param d Delta value
     * @param g Gamma value
     * @param t Theta value
     * @param v Vega value
     * @param r Rho value
     */
    Greeks(double d, double g, double t, double v, double r)
        : delta(d), gamma(g), theta(t), vega(v), rho(r) {}
};

#endif // GREEKS_HPP
