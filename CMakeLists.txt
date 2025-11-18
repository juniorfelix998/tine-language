cmake_minimum_required(VERSION 3.20)
project(tine C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# Compiler warnings and debug info
if(CMAKE_C_COMPILER_ID MATCHES "Clang|GNU")
    add_compile_options(-Wall -Wextra -pedantic -Wno-unused-parameter)
    add_compile_options(-g)  # Debug symbols
endif()

# Include directories
include_directories(include)

# Utility library (used by all components)
add_library(tine_util STATIC
        src/util/arena.c
        src/util/vector.c
        src/util/hashmap.c
)

# Core compiler/interpreter library
add_library(tine_core STATIC
        src/token.c
        src/lexer.c
        src/ast.c
        src/parser.c
        src/semantic.c
        src/diagnostics.c
        src/interpreter.c
        src/ir.c
        src/vm.c
        src/codegen.c
        src/repl.c
)
target_link_libraries(tine_core tine_util)

# Main executable
add_executable(tine src/main.c
        include/tine/repl.h)
target_link_libraries(tine tine_core tine_util)

# Enable testing
enable_testing()

# Test executable
add_executable(tine_tests
        tests/test_vm.c
        tests/test_lexer.c
        tests/test_parser.c
        tests/test_semantic.c
        tests/test_interpreter.c
)
target_link_libraries(tine_tests tine_core tine_util)

add_test(NAME TineTests COMMAND tine_tests)

# Print build info
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "C Compiler: ${CMAKE_C_COMPILER_ID} ${CMAKE_C_COMPILER_VERSION}")