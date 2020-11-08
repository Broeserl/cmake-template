#!/bin/bash

# Delete previous build directory
rm -rf build
# Create build output directory and change to it
mkdir build && cd build || exit
# Execute cmake
cmake .. -DCMAKE_TOOLCHAIN_FILE=../extern/vcpkg/scripts/buildsystems/vcpkg.cmake
# Build
make
