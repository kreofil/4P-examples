# set minimum cmake version
cmake_minimum_required(VERSION 3.21 FATAL_ERROR)

# set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type is Debug" FORCE)
set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type is Release" FORCE)

# Установка переменной со списком исходников
set(HEADER_FILES
    # headers
    ../../01-start/src/figure.h
    ../../01-start/src/rectangle.h
    ../../01-start/src/figure-rectangle.h
    ../../01-start/src/triangle.h
    ../../01-start/src/figure-triangle.h
    ../../01-start/src/container.h
)

set(SOURCE_FILES
    #sources
    ../../01-start/src/figure-in.c
    ../../01-start/src/figures-input.c
    ../../01-start/src/figure-out.c
    figure-perimeter.c
    ../../01-start/src/figure-rectangle-in.c
    ../../01-start/src/figure-rectangle-out.c
    figure-rectangle-perimeter.c
    figure-triangle-perimeter.c
    ../../01-start/src/figure-triangle-in.c
    ../../01-start/src/figure-triangle-out.c
    ../../01-start/src/rectangle-in.c
    ../../01-start/src/rectangle-out.c
    rectangle-perimeter.c
    ../../01-start/src/triangle-in.c
    ../../01-start/src/triangle-out.c
    triangle-perimeter.c
    ../../01-start/src/container-constr.c
    ../../01-start/src/container-in.c
    ../../01-start/src/container-out.c
    container-perimeter-out.c
    main.c
)

add_executable(03-new-func ${SOURCE_FILES})

# Основной режим компиляции: LLVM с уровнем O2.
target_compile_options(03-new-func PRIVATE --backend=llvm -O2)
target_link_options(03-new-func PRIVATE --backend=llvm)

# Линковка программы с библиотекой body
target_link_libraries(03-new-func
  -Wl,--whole-archive
  ppvector
  -Wl,--no-whole-archive
)
