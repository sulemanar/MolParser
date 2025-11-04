# tests/CMakeLists.txt
cmake_minimum_required(VERSION 3.14)

# Find GoogleTest package
find_package(GTest REQUIRED)

# Create a test executable
add_executable(molparser_tests
    test_molparser.cpp
)

# Link the test executable to the library and GoogleTest
target_link_libraries(molparser_tests
    molparser
    GTest::gtest
    GTest::gtest_main
)

# Add the test to CTest
add_test(
    NAME molparser_tests
    COMMAND molparser_tests
)