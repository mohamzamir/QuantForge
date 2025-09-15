#include "domain/Option.hpp"
#include "util/Constants.hpp"
#include <algorithm>
#include <cmath>

using namespace QuantForge::Constants;

// Constructor implementation with validation
Option::Option(double spotPrice, double strikePrice, double riskFreeRate,
               double volatility, double timeToMaturity, const std::string &type)
    : spotPrice_(spotPrice), strikePrice_(strikePrice), riskFreeRate_(riskFreeRate),
      volatility_(volatility), timeToMaturity_(timeToMaturity), type_(normalizeOptionType(type))
{
    validateParameters();
}

// Getter method implementations
double Option::getSpotPrice() const
{
    return spotPrice_;
}

double Option::getStrikePrice() const
{
    return strikePrice_;
}

double Option::getRiskFreeRate() const
{
    return riskFreeRate_;
}

double Option::getVolatility() const
{
    return volatility_;
}

double Option::getTimeToMaturity() const
{
    return timeToMaturity_;
}

std::string Option::getType() const
{
    return type_;
}

bool Option::isCall() const
{
    return type_ == "call";
}

bool Option::isPut() const
{
    return type_ == "put";
}

double Option::getIntrinsicValue() const
{
    if (isCall())
    {
        return std::max(spotPrice_ - strikePrice_, 0.0);
    }
    else
    {
        return std::max(strikePrice_ - spotPrice_, 0.0);
    }
}

void Option::validateParameters() const
{
    // Validate spot price
    if (spotPrice_ <= 0 || spotPrice_ < MIN_PRICE || spotPrice_ > MAX_PRICE)
    {
        throw std::invalid_argument("Spot price must be positive and within reasonable bounds");
    }

    // Validate strike price
    if (strikePrice_ <= 0 || strikePrice_ < MIN_PRICE || strikePrice_ > MAX_PRICE)
    {
        throw std::invalid_argument("Strike price must be positive and within reasonable bounds");
    }

    // Validate volatility
    if (volatility_ < 0 || volatility_ < MIN_VOLATILITY || volatility_ > MAX_VOLATILITY)
    {
        throw std::invalid_argument("Volatility must be non-negative and within reasonable bounds");
    }

    // Validate time to maturity
    if (timeToMaturity_ <= 0 || timeToMaturity_ < MIN_TIME || timeToMaturity_ > MAX_TIME)
    {
        throw std::invalid_argument("Time to maturity must be positive and within reasonable bounds");
    }

    // Validate risk-free rate
    if (riskFreeRate_ < MIN_RATE || riskFreeRate_ > MAX_RATE)
    {
        throw std::invalid_argument("Risk-free rate must be within reasonable bounds");
    }

    // Validate option type
    if (type_ != "call" && type_ != "put")
    {
        throw std::invalid_argument("Option type must be 'call' or 'put'");
    }
}

std::string Option::normalizeOptionType(const std::string &type)
{
    std::string normalized = type;
    std::transform(normalized.begin(), normalized.end(), normalized.begin(), ::tolower);
    return normalized;
}
