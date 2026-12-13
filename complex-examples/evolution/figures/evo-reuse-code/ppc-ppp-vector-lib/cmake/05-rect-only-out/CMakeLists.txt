# set minimum cmake version
cmake_minimum_required(VERSION 3.21 FATAL_ERROR)

# project name and language
set(CMAKE_C_COMPILER ppchibicc CACHE FILEPATH "Компилятор C")
project(05-rect-only-out)

set(CMAKE_C_STANDARD 17)

set(BUILD_DIR "${CMAKE_BINARY_DIR}")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${BUILD_DIR}/../../../bin")

#set(CMAKE_INCLUDE_CURRENT_DIR ON)
include_directories(BEFORE
    ../../vector-lib/include
    ../../01-start/src
    ../../05-rect-only-out/src
)
link_directories(../../lib)

add_subdirectory("../../05-rect-only-out/src" "bin")