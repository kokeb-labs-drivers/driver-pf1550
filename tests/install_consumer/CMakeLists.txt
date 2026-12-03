# SPDX-License-Identifier: MIT
# Copyright (c) 2026 The driver-pf1550 authors
# A project outside the source tree that uses only the installed package:
# find_package(pf1550) and pf1550::pf1550. Run by tests/check_install.cmake.
cmake_minimum_required(VERSION 3.16)
project(pf1550_install_consumer LANGUAGES CXX)

# A consumer that builds as ISO C++20 with -pedantic-errors: the installed headers need no extension.
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(pf1550 0.1 REQUIRED CONFIG)

add_executable(consumer main.cpp)
target_link_libraries(consumer PRIVATE pf1550::pf1550)
target_compile_options(consumer PRIVATE -fno-exceptions -fno-rtti -pedantic-errors)
