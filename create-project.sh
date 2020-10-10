#!/bin/bash

if [ $# -eq 0 ]
  then
    echo "Name for Cmake project is missing!"
    exit 1
fi

new_name=$1

# Copy all files to new folder
create_output_project_folder() {

  mkdir $new_name
  rsync -av * $new_name --exclude=$new_name
  cp -r .gitignore $new_name
  rm $new_name/create-project.sh
  cd $new_name 
}

# Set given project name in CMakeLists.txt
set_project_name() {

  filename=CMakeLists.txt
  placeholder=template
  
  sed -i "s/$placeholder/$new_name/" $filename
}

# Move create project out ouf git repo
move_created_project() {

  cd ..
  mv $new_name ../$new_name
}

create_output_project_folder
set_project_name
move_created_project
