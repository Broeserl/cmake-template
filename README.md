# Easy cmake template

## Setup
- Renaming the cloned directory to the name of choice
- Change into the directory
- Execute the `create-project.sh` with the project name as parameter
```
./create-project.sh new_project_name
```
- Now you got a standard template project with gtest integration and tests

## Needed dependencies

### GTest
```
apt install libgtest-dev
cd /usr/src/gtest
sudo cmake CMakeLists.txt
sudo make
sudo cp ./lib/libgtest*.a /usr/lib
```
