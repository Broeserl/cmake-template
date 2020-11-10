#!/bin/bash

if [ $# -eq 0 ]
  then
    echo "Name for Cmake project is missing!"
    exit 1
fi

new_name=$1

# Delete existing .git directory
delete_existing_git_dir() {
  rm -rf .git
}

# Initialize git directory
initialize_git() {
  git init
}

# Set given project name in CMakeLists.txt
set_project_name() {

  files="CMakeLists.txt vcpkg.json"
  placeholder=template

  for file in $files; do
    sed -i "s/$placeholder/$new_name/" $file
  done
}

initialize_vcpkg() {
  extern/vcpkg/bootstrap-vcpkg.sh
  extern/vcpkg/vcpkg install --feature-flags=manifests
}

set_project_name
delete_existing_git_dir
initialize_git
initialize_vcpkg
