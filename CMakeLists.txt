cmake_minimum_required(VERSION 3.15)

project(template)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_compile_options("-DELPP_THREAD_SAFE")

# Variables used
set(BIN ${CMAKE_PROJECT_NAME}_run)
set(BIN_TST ${CMAKE_PROJECT_NAME}_tst)
set(LIB ${CMAKE_PROJECT_NAME})
set(LIB_EASY_LOG easylogging)
set(LIB_INI ini)
set(include_dirs "")

# adding subdirectories
add_subdirectory(code)
add_subdirectory(test)
add_subdirectory(main)

link_directories(${CMAKE_PREFIX_PATH}/lib)
