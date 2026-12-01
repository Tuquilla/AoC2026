cmake_minimum_required(VERSION 3.29)
project(AoC2026)

set(CMAKE_CXX_STANDARD 23)

set(UTILS utils/input_reader.cpp)

add_executable(day1
        day1/main.cpp
        ${UTILS}
)