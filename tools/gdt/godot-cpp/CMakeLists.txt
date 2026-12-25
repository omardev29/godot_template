# godot-cpp vendorizado y ya generado: compilarlo no necesita Python. Lo invoca gdt.
cmake_minimum_required(VERSION 3.20)
project(godot-cpp CXX)
set(CMAKE_CXX_STANDARD 17)
include(${CMAKE_CURRENT_SOURCE_DIR}/../common.cmake)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/*.cpp gen/src/*.cpp)
add_library(godot-cpp STATIC ${SOURCES})
target_include_directories(godot-cpp PUBLIC include gen/include)
set_target_properties(godot-cpp PROPERTIES ARCHIVE_OUTPUT_DIRECTORY $<1:${CMAKE_BINARY_DIR}>)
