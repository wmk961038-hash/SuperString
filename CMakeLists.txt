cmake_minimum_required(VERSION 3.25)
project(SuperString LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)

add_executable(SUPERSTRING main.cpp src/VECTOR.h
    src/SuperString.h
    test.cpp)

add_executable(TEST TEST.cpp)