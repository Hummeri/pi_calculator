# Require a modern version of CMake
cmake_minimum_required(VERSION 3.15)

# Name your project and specify the language
project(pi_calculator CXX)

# Force the compiler to use modern C++ (e.g., C++20)
set(CMAKE_CXX_STANDARD 20) # boost requires atleast c++11
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Find the Boost package
find_package(Boost REQUIRED)

# Tell CMake to create an executable from your source file
add_executable(pi_calculator 
    src/main.cpp
    )

# 2. Add your custom library source files (.cpp)
# While this is almost same as add_executable, I can add conditions so cmake can add libraries conditionally,
# such as platform(windows,mac,linux) specific libraries. 

target_sources(pi_calculator  PRIVATE 
    src/monte_carlo.cpp
)

# point directory of libraries stored
# PRIVATE flag is used to tell other projects should not have access to this code
# use PRIVATE, PUBLIC, and INTERFACE for creating libraries other code needs to link into.
target_include_directories(pi_calculator PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)


# Add Boost to linking command
target_link_libraries(pi_calculator PRIVATE Boost::boost)