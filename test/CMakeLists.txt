################################
# Unit Tests
################################
# Add include files of lib to test
include_directories(${include_dirs})
# Add test cpp file
add_executable( ${BIN_TST} main_test.cpp )
# Link test executable against gtest, gtest_main & lib to test
target_link_libraries(${BIN_TST} ${LIB} gtest gtest_main)