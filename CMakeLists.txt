# Minimum version of CMake required
cmake_minimum_required(VERSION 3.16)

# Name of your project and language
project(Pokemon_game_tool LANGUAGES CXX)

# Use C++17 standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find the Raylib library on your system
find_package(raylib REQUIRED)

# Tell CMake which files to compile
add_executable(Pokemon_games_tool
    brain.cpp
)

# Link Raylib to your executable
target_link_libraries(Pokemon_games_tool raylib)
