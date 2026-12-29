cmake_minimum_required(VERSION 3.16)
project(task3_advanced_sql_select_query_builder CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(task3_tests main.cpp)
target_include_directories(task3_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

enable_testing()
add_test(NAME task3_tests COMMAND task3_tests)
