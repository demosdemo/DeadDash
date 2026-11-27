cmake_minimum_required(VERSION 3.10)

project(DeadDash:V0.1 C)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
find_package(raylib QUIET)
if(NOT raylib_FOUND)
		find_package(PkgConfig REQUIRED)
