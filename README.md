# Easy cmake template

## Setup
- Checking out the git repository:
```
git clone --recurse-submodules git@gitlab.msys-gmbh.de:dev/easy-cmake-template.git
```
- Renaming the cloned directory to the name of choice
- Change into the directory
- Execute the `create-project.sh` with the project name as parameter
```
./create-project.sh new_project_name
```
- Now you got a standard template project with gtest integration and tests

## Further steps
- For adding additional libraries add them to the vcpkg.json file, if vcpkg supports these libs
- After adjusting the `vcpkg.json` file you have to install & build the libs
```
# Execute this within the cmake root folder
./init_vcpkg_helper.sh
```

## Important note
If you created a project out of this template, you have to be aware of this:
- After each `git clone` of the project you have to do this
```
# Execute this within the cmake root folder
./init_vcpkg_helper.sh
```
