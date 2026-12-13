# set minimum cmake version
cmake_minimum_required(VERSION 3.20 FATAL_ERROR)

set(CMAKE_C_COMPILER ppchibicc CACHE FILEPATH "Компилятор C")

project(evo-demo)    # Название проекта

# set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type is Debug" FORCE)
set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type is Release" FORCE)

set(BUILD_DIR "${CMAKE_BINARY_DIR}")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${BUILD_DIR}/../bin")

# Установка переменной со списком исходников
set(HEADER_FILES
    # headers
    figure.h
    rectangle.h
    figure-rectangle.h
    triangle.h
    figure-triangle.h
    container.h
)

set(SOURCE_FILES
    #sources
    figure-in.c
    figures-input.c
    figure-out.c
    figure-perimeter.c
    figure-rectangle-in.c
    figure-rectangle-out.c
    figure-rectangle-perimeter.c
    figure-triangle-in.c
    figure-triangle-out.c
    figure-triangle-perimeter.c
    rectangle-in.c
    rectangle-out.c
    rectangle-perimeter.c
    triangle-in.c
    triangle-out.c
    triangle-perimeter.c
    container-constr.c
    container-in.c
    container-out.c
    container-perimeter-out.c
    main.c
)

add_executable(evo-demo ${SOURCE_FILES})

# Основной режим компиляции: LLVM с уровнем O2.
target_compile_options(evo-demo PRIVATE --backend=llvm -O2)
target_link_options(evo-demo PRIVATE --backend=llvm)

# Prepared by ppc-const-cmake. Source transformation is an explicit, one-time step.
include([[/home/al/Projects/git-my/pp-chibicc/cmake/PpchibiccClosedProgram.cmake]])
foreach(_ppc_const_target IN ITEMS [[evo-demo]])
  if(NOT TARGET "${_ppc_const_target}")
    message(FATAL_ERROR "Prepared project target does not exist: ${_ppc_const_target}")
  endif()
  get_target_property(_ppc_const_kind "${_ppc_const_target}" TYPE)
  if(_ppc_const_kind STREQUAL "OBJECT_LIBRARY")
    ppchibicc_enable_closed_program("${_ppc_const_target}")
  else()
    ppchibicc_enable_closed_program("${_ppc_const_target}" OPTIMIZATION 2)
  endif()
endforeach()
unset(_ppc_const_target)
unset(_ppc_const_kind)
