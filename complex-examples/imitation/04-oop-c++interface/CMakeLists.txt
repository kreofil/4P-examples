# set minimum cmake version
cmake_minimum_required(VERSION 3.20 FATAL_ERROR)
project(imitation)               # Название проекта
set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type is Debug" FORCE)

SET(CMAKE_CPP_COMPILER g++)
# SET(CMAKE_CPP_COMPILER clang++)
set(CMAKE_CPP_STANDARD 17)

set(BUILD_DIR "${CMAKE_BINARY_DIR}")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${BUILD_DIR}/../bin")

# Установка переменной со списком исходников
set(SOURCE_FILES
    # headers
    figure.h
    inout.h
    calc.h
    rectangle.h
    triangle.h
    container.h

    #sources
    figure.cpp
    rectangle.cpp
    triangle.cpp
    container.cpp
    main.cpp
)

add_executable(imitation ${SOURCE_FILES})
