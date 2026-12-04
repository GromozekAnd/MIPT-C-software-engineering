
cmake_minimum_required(VERSION 3.28)

##########################################################################

project(libraries VERSION 24.02.06 LANGUAGES CXX)

##########################################################################

set(CMAKE_CXX_STANDARD 23)

set(CMAKE_CXX_STANDARD_REQUIRED True)

set(CMAKE_CXX_EXTENSIONS OFF)

##########################################################################

add_compile_options("$<$<COMPILE_LANGUAGE:CXX>:-Wall;-Wextra;-Wpedantic>")

##########################################################################

set(Boost_USE_STATIC_LIBS    ON)

set(Boost_USE_STATIC_RUNTIME ON)

##########################################################################

find_package(Boost 1.90 REQUIRED COMPONENTS filesystem)

##########################################################################

add_library            (test_v1 SHARED source/test_v1.cpp)

target_compile_options (test_v1 PRIVATE -O0)

##########################################################################

add_library            (test_v2 SHARED source/test_v2.cpp)

target_compile_options (test_v2 PRIVATE -O0)

##########################################################################

add_executable         (main source/main.cpp)

target_compile_options (main PRIVATE -O0)

target_link_libraries  (main PRIVATE Boost::headers Boost::filesystem)

##########################################################################
