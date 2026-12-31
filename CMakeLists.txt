cmake_minimum_required(VERSION 3.20)
project(engine2d LANGUAGES CXX)

# Use standard C++17, without compiler-specific extensions
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# High warning level (each compiler has its own flags)
if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Programs: name, then source file
add_executable(engine2d main.cpp)
add_executable(tests tests.cpp)

# Tests: the program always exits with 0, so look for "FAIL:" in its output
enable_testing()
add_test(NAME vec2_tests COMMAND tests)
set_tests_properties(vec2_tests PROPERTIES FAIL_REGULAR_EXPRESSION "FAIL:")
