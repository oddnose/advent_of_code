cmake_minimum_required(VERSION 3.10.0)
project(advent_of_code VERSION 0.1.0 LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 23)

set(SOURCE_FILES 
	src/2026/day_1.cpp
	src/2026/day_2.cpp
	src/2026/day_3.cpp
	src/2026/day_4.cpp
	src/2026/day_5.cpp
	src/2026/day_6.cpp
	src/2026/day_7.cpp
	src/2026/day_8.cpp
)
set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -g")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(aoc_lib ${SOURCE_FILES})

add_executable(aoc src/main.cpp)
target_link_libraries(aoc PRIVATE aoc_lib)

target_include_directories(aoc PRIVATE src)
