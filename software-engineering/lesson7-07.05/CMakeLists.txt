
cmake_minimum_required(VERSION 3.28)

##########################################################################

project(profile VERSION 24.02.06 LANGUAGES CXX)

##########################################################################

set(CMAKE_CXX_STANDARD 23)

set(CMAKE_CXX_STANDARD_REQUIRED True)

set(CMAKE_CXX_EXTENSIONS OFF)

##########################################################################

add_compile_options("$<$<COMPILE_LANGUAGE:CXX>:-Wall;-Wextra;-Wpedantic>")

##########################################################################

find_package(GTest REQUIRED COMPONENTS)

find_package(benchmark REQUIRED COMPONENTS)

##########################################################################

add_executable         (07.04 source/07.04.cpp)

target_compile_options (07.04 PRIVATE -O0)

target_link_libraries  (07.04 PRIVATE GTest::gtest_main)

##########################################################################

add_executable         (07.05 source/07.05.cpp)

target_compile_options (07.05 PRIVATE -O3)

target_link_libraries  (07.05 PRIVATE benchmark::benchmark)

##########################################################################
