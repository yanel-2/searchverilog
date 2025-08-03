cmake_minimum_required(VERSION 4.1)
project(read_verilogbymyself)

set(CMAKE_CXX_STANDARD 20)
add_executable(read_verilogbymyself main.cpp
        read.cpp
        read.h)
target_link_options(read_verilogbymyself PRIVATE "-Wl,--stack=67108864")

