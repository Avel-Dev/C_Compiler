cmake_minimum_required(VERSION 3.16)

project(C_Compiler LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

add_executable(C_Compiler
    src/main.c
    src/lexer.c
    src/lexer.h
    src/parser.c
    src/parser.h
    src/utility.h
    src/utility.c
    src/ast_types.h
    src/compiler.h
    src/compiler.c
)
