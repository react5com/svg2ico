cmake_minimum_required(VERSION 3.15)

# Set the project name
project(Svg2IcoTests)

# Define UNICODE
add_definitions(-DUNICODE -D_UNICODE)

find_package(Catch2 3 REQUIRED)

# Enable testing
enable_testing()

# Add the test executable
add_executable(Svg2IcoTests 
  Svg2IcoTest.cpp
)

# Link Svg2Ico and Catch2 to the test executable
target_link_libraries(Svg2IcoTests PRIVATE Svg2Ico Catch2::Catch2WithMain)

target_compile_features(Svg2IcoTests PRIVATE cxx_std_20)

# Discover tests
include(CTest)
include(Catch)
catch_discover_tests(Svg2IcoTests)