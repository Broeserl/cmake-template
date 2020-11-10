#!/bin/bash

initialize_submodules() {
git submodule update --init --recursive
}

initialize_vcpkg() {
  extern/vcpkg/bootstrap-vcpkg.sh
  extern/vcpkg/vcpkg install --feature-flags=manifests
}

initialize_submodules
initialize_vcpkg
