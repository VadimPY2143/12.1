cmake_minimum_required(VERSION 3.14)
project(Lab_12_1)

set(CMAKE_CXX_STANDARD 20)

include(FetchContent)

# GoogleTest
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/heads/main.zip
)
FetchContent_MakeAvailable(googletest)

enable_testing()

# Основна програма
add_executable(lab_program
        main.cpp
        functions.cpp
)

# Unit тести
add_executable(lab_tests
        test_functions.cpp
        functions.cpp
)

target_link_libraries(lab_tests
        GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(lab_tests)
