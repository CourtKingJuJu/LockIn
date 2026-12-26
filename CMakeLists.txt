cmake_minimum_required(VERSION 3.23)

project(LockIn)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(LockIn)

target_sources(LockIn PRIVATE src/main.c src/flags.h)