cmake_minimum_required(VERSION 3.29)
project(AoC2026)

set(CMAKE_CXX_STANDARD 23)

set(UTILS utils/input_reader.cpp)

add_executable(day1
        day1/day1.cpp
        ${UTILS}
)
add_executable(day2
        day2/day2.cpp
        ${UTILS}
)

add_executable(day3
        day3/day3.cpp
        ${UTILS}
)

add_executable(day5
        day5/day5.cpp
        ${UTILS}
)

add_executable(day6
        day6/day6.cpp
        ${UTILS}
)

add_executable(day10
        day10/day10.cpp
        ${UTILS}
)