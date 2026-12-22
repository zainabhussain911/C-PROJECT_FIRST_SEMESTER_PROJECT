cmake_minimum_required(VERSION 3.10)
project(LOLBinRunner LANGUAGES CXX)

add_executable(LOLBinRunner src/main.cpp)
target_compile_features(LOLBinRunner PRIVATE cxx_std_11)

if(MSVC)
    target_compile_options(LOLBinRunner PRIVATE /W4)
else()
    target_compile_options(LOLBinRunner PRIVATE -Wall -Wextra -pedantic)
endif()
