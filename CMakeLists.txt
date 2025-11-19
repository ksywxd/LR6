cmake_minimum_required(VERSION 4.0)
project(LR6)

set(CMAKE_CXX_STANDARD 20)

add_subdirectory(googletest)

include_directories(include)

add_executable(LR6
        src/main.cpp
        src/default.cpp
        src/task1F.cpp
        src/task2F.cpp
        src/task3F.cpp
)

add_executable(default_tests tests/testsDefault.cpp src/default.cpp)
target_include_directories(default_tests PRIVATE include)
target_link_libraries(default_tests gtest gtest_main)

add_executable(task1_tests tests/tests1.cpp src/default.cpp src/task1F.cpp)
target_include_directories(task1_tests PRIVATE include)
target_link_libraries(task1_tests gtest gtest_main)

add_executable(task2_tests tests/tests2.cpp src/default.cpp src/task2F.cpp)
target_include_directories(task2_tests PRIVATE include)
target_link_libraries(task2_tests gtest gtest_main)

add_executable(task3_tests tests/tests3.cpp src/default.cpp src/task3F.cpp)
target_include_directories(task3_tests PRIVATE include)
target_link_libraries(task3_tests gtest gtest_main)
