# Compila gdx donde no hay un `c++` a mano (Windows con Visual Studio):
#   cmake -S tools/gdx/herramienta -B build && cmake --build build --config Release
cmake_minimum_required(VERSION 3.20)
project(gdx CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_MSVC_RUNTIME_LIBRARY MultiThreaded)
add_executable(gdx ../gdx.cpp)
if(MSVC)
    target_compile_options(gdx PRIVATE /utf-8 /EHsc)
endif()
