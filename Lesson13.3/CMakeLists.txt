cmake_minimum_required(VERSION 3.16)

project(behavioral_patterns_hw LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_subdirectory(task1_command)
add_subdirectory(task2_observer)
add_subdirectory(task3_chain_of_responsibility)
