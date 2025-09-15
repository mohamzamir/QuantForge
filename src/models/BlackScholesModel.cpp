#include "models/BlackScholesModel.hpp"
#include "util/Constants.hpp"
#include <cmath>
#include <iostream>

using namespace QuantForge::Constants;

BlackScholesModel::BlackScholesModel() {}

double BlackScholesModel::calculatePrice(const Option &option) const
{
    double d1 = calculateD1(option);
    double d2 = calculateD2(option);

    if (option.isCall())
    {
        return option.getSpotPrice() * normcdf(d1) -
               option.getStrikePrice() * exp(-option.getRiskFreeRate() * option.getTimeToMaturity()) * normcdf(d2);
    }
    else
    {
        return option.getStrikePrice() * exp(-option.getRiskFreeRate() * option.getTimeToMaturity()) * normcdf(-d2) -
               option.getSpotPrice() * normcdf(-d1);
    }
}

Greeks BlackScholesModel::calculateGreeks(const Option &option) const
{
    Greeks greeks;

    double S = option.getSpotPrice();
    double K = option.getStrikePrice();
    double r = option.getRiskFreeRate();
    double sigma = option.getVolatility();
    double T = option.getTimeToMaturity();

    double d1 = calculateD1(option);
    double d2 = calculateD2(option);

    // Standard normal probability density function
    double phi_d1 = exp(-0.5 * d1 * d1) / SQRT_2_PI;

    // Delta: ∂V/∂S
    if (option.isCall())
    {
        greeks.delta = normcdf(d1);
    }
    else
    {
        greeks.delta = normcdf(d1) - 1.0;
    }

    // Gamma: ∂²V/∂S² (same for both calls and puts)
    greeks.gamma = phi_d1 / (S * sigma * sqrt(T));

    // Theta: ∂V/∂t (negative of time decay)
    double discount_factor = exp(-r * T);
    if (option.isCall())
    {
        greeks.theta = -S * phi_d1 * sigma / (2 * sqrt(T)) -
                       r * K * discount_factor * normcdf(d2);
    }
    else
    {
        greeks.theta = -S * phi_d1 * sigma / (2 * sqrt(T)) +
                       r * K * discount_factor * normcdf(-d2);
    }

    // Vega: ∂V/∂σ (same for both calls and puts)
    greeks.vega = S * sqrt(T) * phi_d1;

    // Rho: ∂V/∂r
    if (option.isCall())
    {
        greeks.rho = K * T * discount_factor * normcdf(d2);
    }
    else
    {
        greeks.rho = -K * T * discount_factor * normcdf(-d2);
    }

    return greeks;
}

std::string BlackScholesModel::getModelName() const
{
    return "Black-Scholes";
}

double BlackScholesModel::calculateD1(const Option &option) const
{
    double S = option.getSpotPrice();
    double K = option.getStrikePrice();
    double r = option.getRiskFreeRate();
    double sigma = option.getVolatility();
    double T = option.getTimeToMaturity();

    return (log(S / K) + (r + 0.5 * sigma * sigma) * T) / (sigma * sqrt(T));
}

double BlackScholesModel::calculateD2(const Option &option) const
{
    return calculateD1(option) - option.getVolatility() * sqrt(option.getTimeToMaturity());
}
