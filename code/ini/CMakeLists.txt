project(${LIB_INI})

# Get absolute filepath of inc directory
get_filename_component(local_inc_dir inc ABSOLUTE)
# Adding directory to include_dirs variable
set(include_dirs ${include_dirs} ${local_inc_dir} PARENT_SCOPE)

# Setting ini_inc dir for libs which use this one
set(ini_inc ${ini_inc} ${local_inc_dir} PARENT_SCOPE)

# Adding local inc dir to the lib
include_directories(${local_inc_dir} ${include_dirs})

# Getting files to use
file(GLOB HEADER_FILES inc/*.h inc/*.pb.h)
file(GLOB SOURCE_FILES src/*.cpp src/*.cc)

# Creating static library
add_library(${LIB_INI} STATIC
        ${SOURCE_FILES}
        ${HEADER_FILES})
