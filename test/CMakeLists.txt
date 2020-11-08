################################
# Unit Tests
################################
# Look for gtest lib
enable_testing()
find_package(GTest REQUIRED)
# Add include files of lib to test
include_directories(${GTEST_INCLUDE_DIRS} ${include_dirs})
# Add test cpp file
add_executable( ${BIN_TST} main_test.cpp )
# Link test executable against gtest, gtest_main & lib to test
target_link_libraries(${BIN_TST} ${LIB} ${GTEST_BOTH_LIBRARIES} pthread)