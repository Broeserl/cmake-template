cmake_minimum_required(VERSION 3.15)

project(template)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Variables used
set(BIN ${CMAKE_PROJECT_NAME}_run)
set(BIN_TST ${CMAKE_PROJECT_NAME}_tst)
set(LIB lib${CMAKE_PROJECT_NAME})
set(include_dirs "")

# adding subdirectories
add_subdirectory(code)
add_subdirectory(main)

# Printing Include direcotires
message(STATUS "Include Dirs: " ${include_dirs})

link_directories(${CMAKE_PREFIX_PATH}/lib)