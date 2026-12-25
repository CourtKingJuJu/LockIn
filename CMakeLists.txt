cmake_minimum_required(VERSION 3.23)

project(LockIn)

add_executable(LockIn)

target_sources(LockIn PRIVATE src/main.c src/flags.h)