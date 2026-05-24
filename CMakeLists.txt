cmake_minimum_required(VERSION 3.14)
project(StringSortBenchmark CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

add_compile_options(-O2 -Wall)

add_executable(benchmark src/main.cpp)
target_include_directories(benchmark PRIVATE src)
