cmake_minimum_required(VERSION 3.10)
project(calculatore C)

set(CMAKE_C_STANDARD 11)

add_executable(calculatore main.c nopt.c sopt.c rps.c
        animation.c
        animation.h)
