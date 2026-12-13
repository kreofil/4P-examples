# set minimum cmake version
cmake_minimum_required(VERSION 3.20 FATAL_ERROR)
project(imitation)               # Название проекта
set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type is Debug" FORCE)

set(BUILD_DIR "${CMAKE_BINARY_DIR}")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${BUILD_DIR}/../bin")

# Установка переменной со списком исходников
set(SOURCE_FILES
    # headers
    figure.h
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
