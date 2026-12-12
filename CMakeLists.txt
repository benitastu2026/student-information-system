cmake_minimum_required(VERSION 3.16)
project(student_information_system LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_path(PQXX_INCLUDE_DIR NAMES pqxx/pqxx)
find_library(PQXX_LIBRARY NAMES pqxx)

if(NOT PQXX_INCLUDE_DIR OR NOT PQXX_LIBRARY)
    message(FATAL_ERROR "libpqxx development files were not found.")
endif()

add_executable(sis src/main.cpp)
target_include_directories(sis PRIVATE include "${PQXX_INCLUDE_DIR}")
target_link_libraries(sis PRIVATE "${PQXX_LIBRARY}")

include(CTest)
if(BUILD_TESTING)
    add_executable(validation_tests tests/validation_tests.cpp)
    target_include_directories(validation_tests PRIVATE include)
    add_test(NAME validation_tests COMMAND validation_tests)
endif()
