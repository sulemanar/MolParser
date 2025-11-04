# examples/CMakeLists.txt
cmake_minimum_required(VERSION 3.14)

# Example 1: Basic usage of the molecule parser
add_executable(basic_example
    basic_example.cpp
)

target_link_libraries(basic_example
    molparser
)

# Example 2: Advanced usage
add_executable(advanced_example
    advanced_example.cpp
)

target_link_libraries(advanced_example
    molparser
)