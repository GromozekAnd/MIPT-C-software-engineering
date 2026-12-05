
cmake_minimum_required(VERSION 3.28)

##########################################################################

project(tests VERSION 24.02.06 LANGUAGES CXX)

##########################################################################

set(CMAKE_CXX_STANDARD 23)

set(CMAKE_CXX_STANDARD_REQUIRED True)

set(CMAKE_CXX_EXTENSIONS OFF)

##########################################################################

add_compile_options("$<$<COMPILE_LANGUAGE:CXX>:-Wall;-Wextra;-Wpedantic>")

##########################################################################

find_package(GTest REQUIRED COMPONENTS)

##########################################################################

add_executable         (07.04 source/07.04.cpp)

target_compile_options (07.04 PRIVATE -O0)

target_link_libraries  (07.04 PRIVATE GTest::gtest_main)

##########################################################################
