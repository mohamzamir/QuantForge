#include "Factory/PricingModelFactory.hpp"
#include "domain/Option.hpp"
#include "domain/Greeks.hpp"
#include <iostream>
#include <memory>
#include <vector>
#include <string>
#include <chrono>
#include <cstdlib>
#include <iomanip>

void printUsage(const char *programName)
{
    std::cout << "Usage: " << programName << " [spotPrice strikePrice riskFreeRate volatility timeToMaturity optionType]" << std::endl;
    std::cout << "Example: " << programName << " 100.0 100.0 0.05 0.2 1.0 call" << std::endl;
    std::cout << "Default values: spot=100, strike=100, rate=0.05, vol=0.2, time=1.0, type=call" << std::endl;
}

int main(int argc, char *argv[])
{
    // Default option parameters
    double spotPrice = 100.0;
    double strikePrice = 100.0;
    double riskFreeRate = 0.05;
    double volatility = 0.2;
    double timeToMaturity = 1.0;
    std::string optionType = "call";

    // Parse command line arguments
    if (argc > 1)
    {
        if (argc == 2 && (std::string(argv[1]) == "-h" || std::string(argv[1]) == "--help"))
        {
            printUsage(argv[0]);
            return 0;
        }

        if (argc == 7)
        {
            try
            {
                spotPrice = std::stod(argv[1]);
                strikePrice = std::stod(argv[2]);
                riskFreeRate = std::stod(argv[3]);
                volatility = std::stod(argv[4]);
                timeToMaturity = std::stod(argv[5]);
                optionType = argv[6];
            }
            catch (const std::exception &e)
            {
                std::cerr << "Error parsing input arguments: " << e.what() << std::endl;
                printUsage(argv[0]);
                return 1;
            }
        }
        else
        {
            std::cerr << "Invalid number of arguments." << std::endl;
            printUsage(argv[0]);
            return 1;
        }
    }

    try
    {
        // Create an Option object with validation
        Option option(spotPrice, strikePrice, riskFreeRate, volatility, timeToMaturity, optionType);

        std::cout << "=== QuantForge Options Pricing ===\n"
                  << std::endl;
        std::cout << "Option Parameters:" << std::endl;
        std::cout << "  Spot Price:     $" << std::fixed << std::setprecision(2) << option.getSpotPrice() << std::endl;
        std::cout << "  Strike Price:   $" << std::fixed << std::setprecision(2) << option.getStrikePrice() << std::endl;
        std::cout << "  Risk-Free Rate: " << std::fixed << std::setprecision(4) << (option.getRiskFreeRate() * 100) << "%" << std::endl;
        std::cout << "  Volatility:     " << std::fixed << std::setprecision(4) << (option.getVolatility() * 100) << "%" << std::endl;
        std::cout << "  Time to Maturity: " << std::fixed << std::setprecision(2) << option.getTimeToMaturity() << " years" << std::endl;
        std::cout << "  Option Type:    " << option.getType() << std::endl;
        std::cout << "  Intrinsic Value: $" << std::fixed << std::setprecision(2) << option.getIntrinsicValue() << std::endl;
        std::cout << std::endl;

        // List of pricing models to use
        std::vector<std::string> models = {"BlackScholes", "Binomial", "MonteCarlo", "FiniteDifference"};

        std::cout << "Pricing Results:" << std::endl;
        std::cout << std::string(80, '-') << std::endl;
        std::cout << std::left << std::setw(20) << "Model"
                  << std::setw(15) << "Price ($)"
                  << std::setw(15) << "Time (ms)"
                  << std::setw(15) << "Delta"
                  << std::setw(15) << "Gamma" << std::endl;
        std::cout << std::string(80, '-') << std::endl;

        // Loop through each model, calculate prices and Greeks, and time the operation
        for (const auto &modelName : models)
        {
            try
            {
                auto model = PricingModelFactory::createModel(modelName);
                if (model)
                {
                    auto start = std::chrono::high_resolution_clock::now();

                    double price = model->calculatePrice(option);
                    Greeks greeks = model->calculateGreeks(option);

                    auto end = std::chrono::high_resolution_clock::now();
                    std::chrono::duration<double, std::milli> duration = end - start;

                    std::cout << std::left << std::setw(20) << model->getModelName()
                              << std::setw(15) << std::fixed << std::setprecision(4) << price
                              << std::setw(15) << std::fixed << std::setprecision(2) << duration.count()
                              << std::setw(15) << std::fixed << std::setprecision(4) << greeks.delta
                              << std::setw(15) << std::fixed << std::setprecision(4) << greeks.gamma << std::endl;
                }
                else
                {
                    std::cerr << "Failed to create " << modelName << " pricing model." << std::endl;
                }
            }
            catch (const std::exception &e)
            {
                std::cerr << "Error with " << modelName << " model: " << e.what() << std::endl;
            }
        }

        std::cout << std::string(80, '-') << std::endl;
        std::cout << "\nNote: Greeks calculated using finite differences for all models except Black-Scholes (analytical)." << std::endl;
    }
    catch (const std::exception &e)
    {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
