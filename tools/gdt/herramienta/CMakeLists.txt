# Compila gdt donde no hay un `c++` a mano (Windows con Visual Studio):
#   cmake -S tools/gdt/herramienta -B build && cmake --build build --config Release
cmake_minimum_required(VERSION 3.20)
project(gdt CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_MSVC_RUNTIME_LIBRARY MultiThreaded)
add_executable(gdt ../gdt.cpp)
if(MSVC)
    target_compile_options(gdt PRIVATE /utf-8 /EHsc)
endif()
