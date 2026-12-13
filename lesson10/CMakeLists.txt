cmake_minimum_required(VERSION 3.15)
project(lesson10 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(lesson10 main.cpp WordCounter.h)

# The program runs from the out folder, so I tell it where text.txt is.
target_compile_definitions(lesson10 PRIVATE DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/")
