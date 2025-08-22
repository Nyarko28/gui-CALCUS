cmake_minimum_required(VERSION 3.16)
project(GraphicCalculator)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find Qt6 components
find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

# Set up Qt6
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Add executable
add_executable(Calculator
    main.cpp
    calculator.cpp
    calculator.h
    unitconverter.cpp
    unitconverter.h
)

# Link Qt6 libraries
target_link_libraries(Calculator Qt6::Core Qt6::Widgets)

# Set output directory
set_target_properties(Calculator PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
) 