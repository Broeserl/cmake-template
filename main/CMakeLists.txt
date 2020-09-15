# Source files used
set(main_SRCS main.cpp)

# Adding include dirs
include_directories(${include_dirs})

# Creating executable
add_executable(${BIN} ${main_SRCS})

# Specify here the libraries this program depends on
target_link_libraries(${BIN} ${LIB})

install(TARGETS ${BIN} DESTINATION bin)