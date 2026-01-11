cmake_minimum_required(VERSION 4.2.0)
project(TinySQL LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 17)
# set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_program(BISON_EXECUTABLE bison
    PATHS /Users/jiaxiaobo/.opt/bison-3.8/bin
    DOC "Path to bison executable: ${BISON_EXECUTABLE}"
    NO_DEFAULT_PATH)
if(NOT BISON_EXECUTABLE)
    message(FATAL_ERROR "Bison executable not found")
else()
    message(STATUS "Found Bison: ${BISON_EXECUTABLE}")
endif()

find_program(FLEX_EXECUTABLE flex
    PATHS /usr/bin
    DOC "Path to flex executable: ${FLEX_EXECUTABLE}"
    NO_DEFAULT_PATH)
if(NOT FLEX_EXECUTABLE)
    message(FATAL_ERROR "Flex executable not found")
else()
    message(STATUS "Found Flex: ${FLEX_EXECUTABLE}")
endif()

find_package(Python3 REQUIRED COMPONENTS Interpreter)
if(NOT Python3_FOUND)
    find_package(Python REQUIRED COMPONENTS Interpreter)
    set(PYTHON_EXECUTABLE ${Python_EXECUTABLE})
else()
    set(PYTHON_EXECUTABLE ${Python3_EXECUTABLE})
endif()

add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/src)

include(FetchContent)

# Google Test Support
FetchContent_Declare(googletest
#    GIT_REPOSITORY "https://github.com/google/googletest.git"
    GIT_REPOSITORY "https://gitcode.com/GitHub_Trending/go/googletest.git"
    GIT_TAG "v1.17.0"
    GIT_SHALLOW FALSE)
#FetchContent_Declare(googletest SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/third_party/googletest)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE) # for Windows CRT
FetchContent_MakeAvailable(googletest)

# Add Test Directory
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/src/include)
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/test)
