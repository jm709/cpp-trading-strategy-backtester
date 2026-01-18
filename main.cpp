#include "backtestEngine.h"
#include "configBuilder.h"
#include "strategyfactory.h"
#include "strategy_types.h"
#include <iostream>
#include <memory>
#include <string>
#include <vector>

// Helper functions with dependency injection
backtestConfig buildConfigInteractive(std::istream& in, std::ostream& out);
std::pair<std::unique_ptr<StrategyFactory>, StrategyParams> 
    selectAndBuildStrategy(std::istream& in, std::ostream& out);
void runAutomaticMode();

int main() {
    std::cout << "=== Backtest System ===\n";
    std::cout << "Run in interactive mode? (y/n): ";
    
    char choice;
    std::cin >> choice;
    std::cin.ignore();
    
    if (choice == 'y' || choice == 'Y') {
        // Interactive mode with dependency injection
        backtestConfig config = buildConfigInteractive(std::cin, std::cout);
        auto [factory, params] = selectAndBuildStrategy(std::cin, std::cout);
        
        backtestEngine engine;
        engine.runBacktest(params, config);
    } else {
        runAutomaticMode();
    }
    
    return 0;
}

void runAutomaticMode() {
    std::cout << "\n=== Running Automatic Demo ===\n";
    
    backtestConfig config = configBuilder()
        .setInitialCapital(100000.0)
        .setStartTime("2024-01-01")
        .setEndTime("2025-12-31")
        .addSymbol("BTC")
        .setSizingPercent(0.10)
        .build();
    
    auto params = StrategyParams::smaCrossover(20, 50, 21);
    
    backtestEngine engine;
    engine.runBacktest(params, config);
}

backtestConfig buildConfigInteractive(std::istream& in, std::ostream& out) {
    double capital, commission, slippage;
    std::string startDate, endDate;
    std::vector<std::string> symbols;
    
    out << "\n=== Configuration ===\n";
    out << "Initial Capital: ";
    in >> capital;
    
    in.ignore();
    out << "Start Date (YYYY-MM-DD): ";
    std::getline(in, startDate);
    
    out << "End Date (YYYY-MM-DD): ";
    std::getline(in, endDate);
    
    out << "Commission: ";
    in >> commission;
    
    out << "Slippage: ";
    in >> slippage;
    
    out << "How many symbols? ";
    int numSymbols;
    in >> numSymbols;
    in.ignore();
    
    for (int i = 0; i < numSymbols; i++) {
        std::string symbol;
        out << "Symbol " << (i+1) << ": ";
        std::getline(in, symbol);
        symbols.push_back(symbol);
    }
    
    return configBuilder()
        .setInitialCapital(capital)
        .setStartTime(startDate)
        .setEndTime(endDate)
        .setCommision(commission)
        .setSlippage(slippage)
        .setSymbols(symbols)
        .setSizingPercent(0.10)
        .build();
}

std::pair<std::unique_ptr<StrategyFactory>, StrategyParams> 
selectAndBuildStrategy(std::istream& in, std::ostream& out) {
    out << "\n=== Strategy Selection ===\n";
    out << "1. SMA Crossover\n";
    out << "2. Bollinger Bands\n";
    out << "Choice: ";
    
    int choice;
    in >> choice;
    in.ignore();
    
    std::unique_ptr<StrategyFactory> factory;
    
    if (choice == 1) {
        factory = std::make_unique<SMACrossoverFactory>();
    } else {
        factory = std::make_unique<BollingerBandsFactory>();
    }
    
    // Each factory knows how to collect its own parameters
    StrategyParams params = factory->collectParams(in, out);
    
    return {std::move(factory), params};
}
