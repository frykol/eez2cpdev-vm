cmake_minimum_required(VERSION 3.16)

project(eez2cpdev-vm LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)


add_executable(eez2cpdev-vm
src/main.cpp src/FileReplacer.cpp src/CRep.cpp
)

target_include_directories(eez2cpdev-vm PRIVATE src)