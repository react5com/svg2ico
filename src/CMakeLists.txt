cmake_minimum_required(VERSION 3.15)

# Set the project name
project(Svg2Ico LANGUAGES CXX)

# Define UNICODE
add_definitions(-DUNICODE -D_UNICODE)

# Add the header-only library target
add_library(Svg2Ico INTERFACE)

# Specify the include directories
target_include_directories(Svg2Ico
  INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
    $<INSTALL_INTERFACE:include>
)

# Link lunasvg dependency
target_link_libraries(Svg2Ico INTERFACE lunasvg::lunasvg)

# Set C++ standard
target_compile_features(Svg2Ico INTERFACE cxx_std_20)
