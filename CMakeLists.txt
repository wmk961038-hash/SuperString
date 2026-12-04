cmake_minimum_required(VERSION 3.25)
project(SuperString LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)

add_executable(SUPERSTRING main.cpp src/entities/VECTOR.h
    src/entities/SuperString.h)

add_executable(TEST TEST.cpp)