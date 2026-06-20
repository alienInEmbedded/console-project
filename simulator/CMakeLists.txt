cmake_minimum_required(VERSION 3.20)

project(ConsoleSimulator)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SDL2 CONFIG REQUIRED)
find_package(SDL2_ttf CONFIG REQUIRED)

file(GLOB_RECURSE SOURCES
    src/*.cpp
    ../src/core/*.cpp
    ../src/platform/desktop/*.cpp
)

add_executable(ConsoleSimulator ${SOURCES})

target_include_directories(ConsoleSimulator PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/../src
)

target_link_libraries(ConsoleSimulator PRIVATE
    SDL2::SDL2
    SDL2::SDL2main
    SDL2_ttf::SDL2_ttf
)