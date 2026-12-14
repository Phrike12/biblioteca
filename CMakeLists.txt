cmake_minimum_required(VERSION 3.16)
project(biblioteca CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
option(BIBLIOTECA_GUI "Constroi a interface Qt" ON)
set(PORTAO -Wall -Wextra -Wpedantic -Wshadow -Wold-style-cast -Wcast-align -Wconversion
    -Wsign-conversion -Wnon-virtual-dtor -Wdouble-promotion -Wformat=2 -Werror)

add_library(nucleo src/biblioteca.cpp)
target_include_directories(nucleo PUBLIC include)
target_compile_options(nucleo PRIVATE ${PORTAO})

add_executable(terminal src/main.cpp)
target_link_libraries(terminal PRIVATE nucleo)
target_compile_options(terminal PRIVATE ${PORTAO})

if(BIBLIOTECA_GUI)
    set(CMAKE_AUTOMOC ON)
    find_package(Qt6 REQUIRED COMPONENTS Widgets)
    add_executable(janela gui/main.cpp gui/janela.cpp)
    target_link_libraries(janela PRIVATE nucleo Qt6::Widgets)
    target_compile_options(janela PRIVATE ${PORTAO})
endif()
