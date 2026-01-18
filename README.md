# Backtesting System

A flexible and extensible C++ backtesting engine for testing trading strategies on historical data. The system supports multiple technical indicators and trading strategies.

Additional indicators, strategies, and data are easily extensible


## Project Structure

```
code/ProjectTemplate/
├── backtestData/           # Historical price data
│   ├── BTC.csv
│   ├── ETH.csv
│   └── SOL.csv
├── savedResults/           # Backtest output files
├── main.cpp                # Entry point
├── backtestEngine.*        # Core backtesting engine
├── backtestPortfolio.*     # Portfolio management
├── backtestConfig.*        # Configuration data structures
├── configBuilder.*         # Builder pattern for config
├── trading_strategy.*      # Base strategy classes
├── smacrossoverstrategy.*  # SMA crossover implementation
├── bollingerBandsStrategy.*# Bollinger bands implementation
├── strategyfactory.*       # Factory pattern for strategies
├── indicators.*            # Technical indicators
├── data.*                  # Data loading and management
└── backtestMetrics.*       # Performance metrics
```

## Prerequisites

- **C++ Compiler** with C++17 support
  - GCC 7.0+ / Clang 5.0+ / MSVC 2017+
- **Build Tools** (choose one):
  - GNU Make
  - CMake 3.10+
  - Qt Creator (for Qt project files)

## Setup Instructions

### 1. Clone the Repository

```bash
git clone <https://github.com/jm709/cpp-trading-strategy-backtester.git>
```

### 2. Choose Your Build Method

#### Option A: Using Make (Simplest)

```bash
make
```

#### Option B: Using CMake

```bash
mkdir build
cd build
cmake ..
make
```

#### Option C: Using Qt Creator

1. Open `ProjectTemplate.pro` in Qt Creator
2. Configure the project
3. Build the project

### 3. Verify Build

After building, you should have an executable:
- **Make/CMake**: `backtest` or `backtest.exe`
- **Qt**: Executable in the build output directory

## Usage

### Running the Program

```bash
./backtest
```

### Interactive Mode

When prompted, choose **interactive mode** (`y`) to configure your backtest:

```
=== Backtest System ===
Run in interactive mode? (y/n): y

=== Configuration ===
Initial Capital: 100000
Start Date (YYYY-MM-DD): 2024-01-01
End Date (YYYY-MM-DD): 2024-12-31
Commission: 0
Slippage: 0
How many symbols? 1
Symbol 1: BTC

=== Strategy Selection ===
1. SMA Crossover
2. Bollinger Bands
Choice: 1
```

### Automatic Mode

Choose **automatic mode** (`n`) for a pre-configured demo backtest:

```
=== Backtest System ===
Run in interactive mode? (y/n): n

=== Running Automatic Demo ===
```

This runs a default SMA Crossover strategy on BTC with $100,000 initial capital.

## Configuration Options

### Backtest Parameters

- **Initial Capital**: Starting portfolio value (e.g., 100000)
- **Date Range**: Start and end dates for the backtest period
- **Commission**: Transaction fee as a constant (e.g., 5)
- **Slippage**: Price slippage as percentage (e.g., 0.1 = 0.1%)
- **Symbols**: List of cryptocurrencies to trade (BTC, ETH, SOL)
- **Sizing Percent**: Portfolio percentage per trade (default: 10%)

### Strategy Parameters

#### SMA Crossover Strategy
- **Fast Period**: Short-term moving average period (e.g., 20)
- **Slow Period**: Long-term moving average period (e.g., 50)
- **RSI Period**: RSI indicator period (e.g., 21)

#### Bollinger Bands Strategy
- **Period**: Bollinger Bands calculation period (e.g., 20)
- **Standard Deviation**: Number of standard deviations (e.g., 2.0)
- **closePeriod**: Uses SMA for closing long/short positions (e.g .,20)
- **closeThreshold**: Calculate close signal based on price deviation from SMA (e.g., 0.02)

## Data Format

The system expects CSV files in the `backtestData/` directory with the following format:

```csv
timestamp,open,high,low,close,volume,...
2024-01-01,42000.0,43000.0,41500.0,42500.0,1000000
2024-01-02,42500.0,43500.0,42000.0,43000.0,1200000
...
```

## Build System Details

All three build systems are maintained and synchronized:

- **Makefile**
- **CMakeLists.txt**
- **ProjectTemplate.pro**: Qt Creator integration (currently configured for CLI mode)

## Adding New Strategies

The system uses a factory pattern for extensibility. To add a new strategy:

1. Create a new strategy class inheriting from `TradingStrategy`
2. Implement the `evaluate()` and `populateMarketState()` methods
3. Create a corresponding factory class
4. Register the factory in the strategy selection menu

Example:

```cpp
class MyCustomStrategy : public TradingStrategy {
public:
    Signal evaluate(const MarketState& state) const override {
        // Your strategy logic here
    }
    
protected:
    void populateMarketState(MarketState& state, size_t index) const override {
        // Populate required indicators
    }
};
```

## Output

Results are saved to `savedResults/` directory as CSV files with timestamp filenames (e.g., `20241214122920.csv`). 


## Common Build Issues

### Missing Compiler
```bash
# Ubuntu/Debian
sudo apt-get install build-essential

# macOS
xcode-select --install

# Windows
# Install MinGW or Visual Studio
```

### CMake Not Found
```bash
# Ubuntu/Debian
sudo apt-get install cmake

# macOS
brew install cmake
```

## License

This project is part of an academic assignment.

## Author

John MacPhie


