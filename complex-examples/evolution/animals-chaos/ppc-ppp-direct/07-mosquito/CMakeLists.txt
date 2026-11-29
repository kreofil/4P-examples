# set minimum cmake version
cmake_minimum_required(VERSION 3.20 FATAL_ERROR)

# SET(CMAKE_C_COMPILER ppclang)
set(CMAKE_C_COMPILER ppchibicc CACHE FILEPATH "Компилятор C")

project(animals)               # Название проекта

# set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type is Debug" FORCE)
set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type is Release" FORCE)

set(BUILD_DIR "${CMAKE_BINARY_DIR}")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${BUILD_DIR}/../bin")

# Установка переменной со списком исходников
set(HEADER_FILES
    # headers
    animals.pph
    swimming-dog.pph
    diving.pph
    eating.pph
    groups.pph
    multimethod.pph
    mosquito.pph
)

set(SOURCE_FILES
    #sources
    animals.ppc
    swimming-dog.ppc
    diving.ppc
    eating.ppc
    groups.ppc
    multimethod.ppc
    mosquito.ppc

    main.ppc
)

# Для того, чтобы clang понимал файлы с другим расширением (ppc, например)
set_source_files_properties(
    ${SOURCE_FILES}
    PROPERTIES
    LANGUAGE C
)

add_executable(animals ${SOURCE_FILES})

# Основной режим компиляции: LLVM с уровнем O2.
target_compile_options(animals PRIVATE --backend=llvm -O2)
target_link_options(animals PRIVATE --backend=llvm)
