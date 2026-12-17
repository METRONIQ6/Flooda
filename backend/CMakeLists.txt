cmake_minimum_required(VERSION 3.10)
project(flooda_native LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(flooda_native SHARED
    src/FloodaNative.cpp
    src/FloodaData.cpp
    src/Features.cpp
    src/Storage.cpp
    src/TerminalUI.cpp
)

target_include_directories(flooda_native PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)
