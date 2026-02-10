cmake_minimum_required(VERSION 3.16)

project(FractalJulia)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -mavx2 ")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fopenmp ")

find_package(fmt CONFIG REQUIRED)

add_executable(fractal_julia main.cpp implementaciones.cpp
)

target_link_libraries(fractal_julia PRIVATE 
    fmt::fmt
)