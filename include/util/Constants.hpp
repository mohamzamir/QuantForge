#ifndef CONSTANTS_HPP
#define CONSTANTS_HPP

namespace QuantForge
{
    namespace Constants
    {
        // Mathematical constants
        constexpr double PI = 3.14159265358979323846;
        constexpr double E = 2.71828182845904523536;
        constexpr double SQRT_2_PI = 2.50662827463100050242; // sqrt(2*PI)
        constexpr double SQRT_2 = 1.41421356237309504880;

        // Financial constants
        constexpr double MIN_PRICE = 1e-10;     // Minimum valid price
        constexpr double MAX_PRICE = 1e6;       // Maximum valid price
        constexpr double MIN_VOLATILITY = 1e-6; // Minimum volatility (0.0001%)
        constexpr double MAX_VOLATILITY = 5.0;  // Maximum volatility (500%)
        constexpr double MIN_TIME = 1e-6;       // Minimum time to maturity (seconds)
        constexpr double MAX_TIME = 50.0;       // Maximum time to maturity (50 years)
        constexpr double MIN_RATE = -0.5;       // Minimum interest rate (-50%)
        constexpr double MAX_RATE = 2.0;        // Maximum interest rate (200%)

        // Model-specific constants
        constexpr int DEFAULT_BINOMIAL_STEPS = 12;
        constexpr int DEFAULT_MONTE_CARLO_SIMULATIONS = 10000;
        constexpr int DEFAULT_FD_TIME_STEPS = 100;
        constexpr int DEFAULT_FD_ASSET_STEPS = 100;

        // Numerical precision
        constexpr double EPSILON = 1e-10;
        constexpr double TOLERANCE = 1e-6;
    }
}

#endif // CONSTANTS_HPP
