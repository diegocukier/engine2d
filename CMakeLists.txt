cmake_minimum_required(VERSION 3.22)
project(engine2d LANGUAGES C CXX)

# raylib (window and drawing), downloaded and compiled by CMake.
# Keep this block above our own compiler options, so they do not apply to raylib.
include(FetchContent)
FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG        6.2
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(raylib)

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
add_executable(demo demo.cpp)

# Only the demo uses raylib
target_link_libraries(demo PRIVATE raylib)

# Tests: the program always exits with 0, so look for "FAIL:" in its output
enable_testing()
add_test(NAME vec2_tests COMMAND tests)
set_tests_properties(vec2_tests PROPERTIES FAIL_REGULAR_EXPRESSION "FAIL:")
