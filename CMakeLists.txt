cmake_minimum_required(VERSION 3.15)

project(template)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_compile_options("-DELPP_THREAD_SAFE")

# Variables used
set(BIN ${CMAKE_PROJECT_NAME}_run)
set(BIN_TST ${CMAKE_PROJECT_NAME}_tst)
set(LIB ${CMAKE_PROJECT_NAME})
set(LIB_INI ini)
set(include_dirs "")
set(CONFIG_FILES ${CMAKE_SOURCE_DIR}/conf/logging.conf
                  ${CMAKE_SOURCE_DIR}/conf/app.conf)

# adding subdirectories
add_subdirectory(code)
add_subdirectory(main)

option(PACKAGE_TESTS "Build the tests" OFF)
if(PACKAGE_TESTS)
    add_subdirectory(test)
endif()

install(TARGETS ${BIN} DESTINATION /usr/bin COMPONENT binaries)
install(FILES ${CONFIG_FILES} DESTINATION /etc COMPONENT config)