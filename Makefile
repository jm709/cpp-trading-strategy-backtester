CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
TARGET = backtest

# List all source files
SOURCES = main.cpp \
          backtestEngine.cpp \
          backtestPortfolio.cpp \
          backtestTransaction.cpp \
          backtestConfig.cpp \
          backtestMetrics.cpp \
          configBuilder.cpp \
          trading_strategy.cpp \
          strategyfactory.cpp \
          smacrossoverstrategy.cpp \
          bollingerBandsStrategy.cpp \
          data.cpp \
          indicators.cpp

# Generate object file names from source files
OBJECTS = $(SOURCES:.cpp=.o)

# Default target
all: $(TARGET)

# Link object files to create executable
$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $(TARGET)

# Compile source files to object files
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean build artifacts
clean:
	rm -f $(OBJECTS) $(TARGET)

# Rebuild everything
rebuild: clean all

# Run the program
run: $(TARGET)
	./$(TARGET)

.PHONY: all clean rebuild run