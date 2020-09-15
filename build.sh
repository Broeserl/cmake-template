#!/bin/bash

# Delete previous build directory
rm -rf build

# Create build output directory and change to it
mkdir build && cd build
# Execute cmake
cmake ..
# Build
make
