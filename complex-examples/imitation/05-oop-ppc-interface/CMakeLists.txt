# set minimum cmake version
cmake_minimum_required(VERSION 3.20 FATAL_ERROR)

# SET(CMAKE_C_COMPILER ppclang)
set(CMAKE_C_COMPILER ppchibicc CACHE FILEPATH "Компилятор C")

project(imitation)               # Название проекта

# set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type is Debug" FORCE)
set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type is Release" FORCE)

set(BUILD_DIR "${CMAKE_BINARY_DIR}")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${BUILD_DIR}/../bin")

# Установка переменной со списком исходников
set(HEADER_FILES
    # headers
    figure.h
    inout.h
    calc.h
    rectangle.h
    triangle.h
    container.h
)

set(SOURCE_FILES
    #sources
    figures-input.c
    rectangle.c
    triangle.c
    container.c
    main.c
)

add_executable(imitation ${SOURCE_FILES})
# Основной режим компиляции: LLVM с уровнем O2.
target_compile_options(imitation PRIVATE --backend=llvm -O2)
target_link_options(imitation PRIVATE --backend=llvm)

target_link_libraries(imitation PRIVATE m)