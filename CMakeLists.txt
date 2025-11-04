cmake_minimum_required(VERSION 3.14)

# Set project name and language
project(MolParser 
    VERSION 1.0.0
    DESCRIPTION "A C++17 library for parsing molecular structure files"
    LANGUAGES CXX)

# Set C++ standard to C++23
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Create the main library target
add_library(molparser
    src/molparser.cpp
    src/atom.cpp
    src/bond.cpp
)

# Set properties for the library
target_include_directories(molparser
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_sources(molparser
    PRIVATE
        include/atom.h
        include/bond.h
)

target_compile_features(molparser
    PUBLIC
        cxx_std_23
)

# Build examples if enabled
option(BUILD_EXAMPLES "Build example programs" ON)
if(BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

# Build tests if enabled
option(BUILD_TESTS "Build test programs" ON)
if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()