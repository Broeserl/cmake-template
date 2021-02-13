project(${LIB})

# Get absolute filepath of include directory
get_filename_component(local_inc_dir inc ABSOLUTE)
# Adding directory to include_dirs variable
set(include_dirs ${include_dirs} ${local_inc_dir} PARENT_SCOPE)

# Adding local inc dir to the lib
include_directories(${local_inc_dir} ${include_dirs})

# Getting files to use
file(GLOB HEADER_FILES inc/*.h inc/*.pb.h)
file(GLOB SOURCE_FILES src/*.cpp src/*.cc)

# Creating static library
add_library(${LIB} STATIC
        ${SOURCE_FILES}
        ${HEADER_FILES})

target_link_libraries(${LIB} ${LIB_INI})