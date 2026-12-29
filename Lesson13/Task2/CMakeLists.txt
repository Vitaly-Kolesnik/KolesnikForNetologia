cmake_minimum_required(VERSION 3.16)
project(task2_sql_select_query_builder CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(task2_tests main.cpp)
target_include_directories(task2_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

enable_testing()
add_test(NAME task2_tests COMMAND task2_tests)
