#include "models/OptionPricingModel.hpp"
#include "util/Constants.hpp"
#include <cmath>

using namespace QuantForge::Constants;

Greeks OptionPricingModel::calculateGreeksFiniteDifference(const Option &option) const
{
    Greeks greeks;

    // Finite difference step size (1% of current value)
    const double h = 0.01;

    // Delta: ∂V/∂S
    Option optionUp = Option(option.getSpotPrice() * (1 + h), option.getStrikePrice(),
                             option.getRiskFreeRate(), option.getVolatility(),
                             option.getTimeToMaturity(), option.getType());
    Option optionDown = Option(option.getSpotPrice() * (1 - h), option.getStrikePrice(),
                               option.getRiskFreeRate(), option.getVolatility(),
                               option.getTimeToMaturity(), option.getType());

    double priceUp = calculatePrice(optionUp);
    double priceDown = calculatePrice(optionDown);
    greeks.delta = (priceUp - priceDown) / (2 * h * option.getSpotPrice());

    // Gamma: ∂²V/∂S²
    double currentPrice = calculatePrice(option);
    greeks.gamma = (priceUp - 2 * currentPrice + priceDown) /
                   (h * h * option.getSpotPrice() * option.getSpotPrice());

    // Theta: ∂V/∂t (negative of time decay)
    Option optionTheta = Option(option.getSpotPrice(), option.getStrikePrice(),
                                option.getRiskFreeRate(), option.getVolatility(),
                                std::max(option.getTimeToMaturity() - h, MIN_TIME), option.getType());
    double priceTheta = calculatePrice(optionTheta);
    greeks.theta = (priceTheta - currentPrice) / h;

    // Vega: ∂V/∂σ
    Option optionVega = Option(option.getSpotPrice(), option.getStrikePrice(),
                               option.getRiskFreeRate(),
                               std::max(option.getVolatility() + h, MIN_VOLATILITY),
                               option.getTimeToMaturity(), option.getType());
    double priceVega = calculatePrice(optionVega);
    greeks.vega = (priceVega - currentPrice) / h;

    // Rho: ∂V/∂r
    Option optionRho = Option(option.getSpotPrice(), option.getStrikePrice(),
                              std::max(option.getRiskFreeRate() + h, MIN_RATE),
                              option.getVolatility(), option.getTimeToMaturity(), option.getType());
    double priceRho = calculatePrice(optionRho);
    greeks.rho = (priceRho - currentPrice) / h;

    return greeks;
}
