cmake_minimum_required(VERSION 3.15)

set(CMAKE_CXX_STANDARD 20)

file(GLOB_RECURSE CREAM_SRC src/*.cpp src/*/*.cpp)

add_executable(cream ${CREAM_SRC})


