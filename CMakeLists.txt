cmake_minimum_required(VERSION 3.28)
project(CTorture3 C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
FetchContent_MakeAvailable(googletest)

add_executable(ctorture3 main.c src/parser/parser.c src/stack/stack_methods.c src/node_stack/node_stack_methods.c)

add_executable(tests tests.cpp src/parser/parser.c src/stack/stack_methods.c src/node_stack/node_stack_methods.c)
target_link_libraries(tests gtest_main)

add_executable(cli cli.c src/parser/parser.c src/stack/stack_methods.c src/node_stack/node_stack_methods.c)
set_target_properties(cli PROPERTIES WIN32_EXECUTABLE FALSE)

add_executable(benchmark src/benchmark.c src/parser/parser.c src/stack/stack_methods.c src/node_stack/node_stack_methods.c)