cmake_minimum_required(VERSION 4.3)
project(system_monitor)

set(CMAKE_CXX_STANDARD 23)

add_executable(system_monitor main.cpp
        Terminal.cpp
        Terminal.h
        CPUMonitor.cpp
        CPUMonitor.h)
