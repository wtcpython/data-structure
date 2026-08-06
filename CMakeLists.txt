cmake_minimum_required(VERSION 3.20)
project(data-structure VERSION 1.0 LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED True)

enable_testing()

find_package(GTest CONFIG REQUIRED)

add_executable(${PROJECT_NAME} src/pro/3-5.cpp)

target_link_libraries(${PROJECT_NAME} PRIVATE GTest::gtest GTest::gtest_main GTest::gmock GTest::gmock_main)

add_test(AllTestsInMain ${PROJECT_NAME})
