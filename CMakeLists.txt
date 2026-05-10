cmake_minimum_required(VERSION 3.15)
project(Svg2Ico)

enable_testing()

# Define UNICODE
add_definitions(-DUNICODE -D_UNICODE)

# Fetch lunasvg dependency
include(FetchContent)
FetchContent_Declare(
    lunasvg
    GIT_REPOSITORY git@github.com:sammycage/lunasvg.git
)
FetchContent_MakeAvailable(lunasvg)

add_subdirectory(src)
add_subdirectory(tests)

install(TARGETS Svg2Ico
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION bin
)

install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/src/
    DESTINATION include
    FILES_MATCHING PATTERN "*.hpp"
)