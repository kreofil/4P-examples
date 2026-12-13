# set minimum cmake version
cmake_minimum_required(VERSION 3.21 FATAL_ERROR)

set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type is Debug" FORCE)

# Установка переменной со списком исходников
set(SOURCE_LIB
    # headers

    #sources
    ppvector.c
    ppgeneral.c
)

# Для того, чтобы clang понимал файлы с другим расширением (ppc, например)
# set_source_files_properties(
#     ${SOURCE_FILES}
#     PROPERTIES
#     LANGUAGE C
# )

# set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type is Debug" FORCE)
set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type is Release" FORCE)

add_library(ppvector STATIC ${SOURCE_LIB})   # Создание статической библиотеки

# Основной режим компиляции: LLVM с уровнем O2.
target_compile_options(ppvector PRIVATE --backend=llvm -O2)
target_link_options(ppvector PRIVATE --backend=llvm)
