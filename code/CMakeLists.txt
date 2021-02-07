# Include path for used libs
set(ini_inc "")
set(easy_log_inc "")

add_subdirectory(ini)
add_subdirectory(easylogging++)
add_subdirectory(lib)

# Important for being able to change include_dirs variable
set(include_dirs ${include_dirs} PARENT_SCOPE)