project(${LIB_EASY_LOG})

# Get absolute filepath of inc directory
get_filename_component(local_inc_dir inc ABSOLUTE)
# Adding directory to include_dirs variable
set(include_dirs ${include_dirs} ${local_inc_dir} PARENT_SCOPE)

# Setting easy_log_inc dir for libs which use this one
set(easy_log_inc ${easy_log_inc} ${local_inc_dir} PARENT_SCOPE)

# Adding local inc dir to the lib
include_directories(${local_inc_dir} ${include_dirs})

# Getting files to use
file(GLOB HEADER_FILES inc/*.h inc/*.pb.h)
file(GLOB SOURCE_FILES src/*.cpp src/*.cc)

# Creating static library
add_library(${LIB_EASY_LOG} STATIC
        ${SOURCE_FILES}
        ${HEADER_FILES})
