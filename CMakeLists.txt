cmake_minimum_required(VERSION 3.20)
project(monkey_interpreter LANGUAGES CXX)

enable_testing()

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(interpreter_core src/lexer.cpp)
target_include_directories(interpreter_core PUBLIC include)

add_executable(monkey_interpreter src/main.cpp)
target_link_libraries(monkey_interpreter PRIVATE interpreter_core)

set(CMAKE_CXX_CLANG_TIDY clang-tidy)

include(FetchContent)

FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.5.4
)

FetchContent_MakeAvailable(Catch2)

add_executable(unit_tests tests/lexer_tests.cpp)

target_link_libraries(unit_tests 
    PRIVATE 
    interpreter_core 
    Catch2::Catch2WithMain
)

add_test(NAME unit_tests COMMAND unit_tests)