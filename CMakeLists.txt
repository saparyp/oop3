cmake_minimum_required(VERSION 3.10)
project(FiguresProject)

set(CMAKE_CXX_STANDARD 17)

add_executable(figures
    src/main.cpp
    src/figure.cpp
    src/triangle.cpp
    src/square.cpp
    src/octagon.cpp
    src/figure_array.cpp
)

target_include_directories(figures PRIVATE include)