cmake_minimum_required(VERSION 3.10)
project(ASCII-Tetris C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(NCURSES REQUIRED ncurses)

add_executable(ascii-tetris
    main.c
    tetris.c
)

# Явно добавляем текущую директорию в системные пути поиска
target_include_directories(ascii-tetris SYSTEM PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# Также добавляем пути ncurses
target_include_directories(ascii-tetris PRIVATE
    ${NCURSES_INCLUDE_DIRS}
)

target_link_libraries(ascii-tetris ${NCURSES_LIBRARIES})
target_compile_options(ascii-tetris PRIVATE ${NCURSES_CFLAGS_OTHER})