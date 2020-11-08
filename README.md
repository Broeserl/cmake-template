# Easy cmake template

## Setup
- Checking out the git repository:
```
git clone --branch with_vcpkg --recurse-submodules git@gitlab.juri-home.de:dev/easy-cmake-template.git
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
extern/vcpkg/vcpkg install --feature-flags=manifests
```
