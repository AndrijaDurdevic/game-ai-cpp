cmake_minimum_required(VERSION 3.16)
project(qubic CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# The search is noticeably slower without optimisation.
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# krizic-kruzic.cpp #includes the other .cpp files, so it is the only translation unit.
add_executable(qubic krizic-kruzic.cpp)
