cmake_minimum_required(VERSION 3.29)
project(CodeForces)

set(CMAKE_CXX_STANDARD 20)

add_executable(CodeForces main.cpp setup.h
        experiment.cpp
        "just my template.cpp"
        test.cpp
        test.cpp)
add_executable(test test.cpp
        test.cpp)