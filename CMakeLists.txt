cmake_minimum_required(VERSION 3.10)

project(BacktestEngine VERSION 1.0 LANGUAGES CXX)

# C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_CXX_EXTENSIONS OFF)

# Output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# Compiler-specific flags
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Wpedantic")
    set(CMAKE_CXX_FLAGS_DEBUG "-g -O0")
    set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG")
elseif(MSVC)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /W4")
endif()

# Option to enable/disable optimizations
option(ENABLE_OPTIMIZATION "Enable compiler optimizations" ON)

# Source files
set(SOURCES
    main.cpp
    backtestEngine.cpp
    backtestPortfolio.cpp
    backtestTransaction.cpp
    backtestConfig.cpp
    backtestMetrics.cpp
    configBuilder.cpp
    trading_strategy.cpp
    strategyfactory.cpp
    smacrossoverstrategy.cpp
    bollingerBandsStrategy.cpp
    data.cpp
    indicators.cpp
)

set(HEADERS
    backtestEngine.h
    backtestPortfolio.h
    backtestTransaction.h
    backtestConfig.h
    backtestMetrics.h
    configBuilder.h
    trading_strategy.h
    strategyfactory.h
    smacrossoverstrategy.h
    bollingerBandsStrategy.h
    strategy_types.h
    data.h
    indicators.h
)

# Create executable
add_executable(backtest ${SOURCES} ${HEADERS})

# Include directories
target_include_directories(backtest 
    PRIVATE 
        ${CMAKE_CURRENT_SOURCE_DIR}
)

# Link math library if needed (for sqrt, etc.)
if(UNIX AND NOT APPLE)
    target_link_libraries(backtest m)
endif()

# Print build information
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ Compiler: ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}")
message(STATUS "C++ Flags: ${CMAKE_CXX_FLAGS}")