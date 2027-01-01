# Compila el C++ del juego. Lo invoca gdt, que pasa los GDT_*.
cmake_minimum_required(VERSION 3.20)
project(game C CXX)
set(CMAKE_CXX_STANDARD ${GDT_CXX_STANDARD})
include(${CMAKE_CURRENT_SOURCE_DIR}/common.cmake)

set(GEN_DIR ${GDT_GAME_DIR}/gdt/gen)
set(BIN_DIR ${GDT_GAME_DIR}/gdt/bin)
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS ${GEN_DIR}/bind/*.cpp ${GEN_DIR}/src/*.cpp ${GEN_DIR}/src/*.cc ${GEN_DIR}/src/*.cxx ${GEN_DIR}/src/*.c)

if(GDT_TARGET STREQUAL "web")
    # Para Emscripten un módulo lateral es un "ejecutable".
    add_executable(game ${GEN_DIR}/register.cpp ${SOURCES})
    set_target_properties(game PROPERTIES SUFFIX .wasm)
elseif(GDT_TARGET STREQUAL "ios")
    add_library(game STATIC ${GEN_DIR}/register.cpp ${SOURCES})
else()
    add_library(game SHARED ${GEN_DIR}/register.cpp ${SOURCES})
endif()

target_include_directories(game PRIVATE ${GEN_DIR} ${GEN_DIR}/src ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/godot-cpp/include ${CMAKE_CURRENT_SOURCE_DIR}/godot-cpp/gen/include ${GDT_INCLUDES} ${GDT_SOURCE_DIR})
target_compile_definitions(game PRIVATE ${GDT_DEFINITIONS})
if(GDT_AUTO_INCLUDES) # [cpp] auto_includes: delante de cada fichero del juego
    target_precompile_headers(game PRIVATE $<$<COMPILE_LANGUAGE:CXX>:${GEN_DIR}/common.hpp>)
endif()

if(MSVC)
    target_link_libraries(game PRIVATE ${GDT_GODOT_CPP_DIR}/godot-cpp.lib)
    target_compile_options(game PRIVATE /wd5030) # atributos de gdt: [[Range(0, 10)]]
else()
    target_link_libraries(game PRIVATE ${GDT_GODOT_CPP_DIR}/libgodot-cpp.a)
    target_compile_options(game PRIVATE $<$<CXX_COMPILER_ID:GNU>:-Wno-attributes> $<$<NOT:$<CXX_COMPILER_ID:GNU>>:-Wno-unknown-attributes>)
    if(GDT_BUILD_TYPE STREQUAL "debug")
        target_compile_options(game PRIVATE -O0) # lo que importa en debug es recompilar en un suspiro
    elseif(NOT APPLE AND NOT GDT_TARGET STREQUAL "web")
        target_link_options(game PRIVATE -s -Wl,--gc-sections)
    elseif(GDT_TARGET STREQUAL "macos")
        target_link_options(game PRIVATE -Wl,-S -Wl,-x -Wl,-dead_strip)
    endif()
    # Solo en release: la libstdc++ estática trae símbolos STB_GNU_UNIQUE, y con ellos Linux
    # no descarga nunca la librería. El hot reload "recargaría" la vieja, sin métodos.
    if(MINGW OR (GDT_TARGET MATCHES "^linux" AND GDT_BUILD_TYPE STREQUAL "release"))
        target_link_options(game PRIVATE -static-libgcc -static-libstdc++)
    endif()
    if(MINGW)
        target_link_options(game PRIVATE -static)
    endif()
endif()

set(PREFIX "")
if(GDT_TARGET MATCHES "^android")
    set(PREFIX lib) # Android no admite otro nombre: Godot exporta el APK sin la librería, y solo lo dice en el log
endif()
set_target_properties(game PROPERTIES
    PREFIX "${PREFIX}" OUTPUT_NAME game.${GDT_TARGET}.${GDT_BUILD_TYPE}
    RUNTIME_OUTPUT_DIRECTORY $<1:${BIN_DIR}> LIBRARY_OUTPUT_DIRECTORY $<1:${BIN_DIR}>
    ARCHIVE_OUTPUT_DIRECTORY $<1:${CMAKE_BINARY_DIR}>) # .lib de importación y .a de iOS

if(GDT_TARGET STREQUAL "ios")
    set(XCFRAMEWORK ${BIN_DIR}/game.ios.${GDT_BUILD_TYPE}.xcframework)
    add_custom_command(TARGET game POST_BUILD
        COMMAND libtool -static -o ${CMAKE_BINARY_DIR}/all.a $<TARGET_FILE:game> ${GDT_GODOT_CPP_DIR}/libgodot-cpp.a
        COMMAND ${CMAKE_COMMAND} -E rm -rf ${XCFRAMEWORK}
        COMMAND xcodebuild -create-xcframework -library ${CMAKE_BINARY_DIR}/all.a -output ${XCFRAMEWORK})
endif()

# Lo que añada el juego: flags, librerías... GLOB, para enterarse también cuando se crea.
file(GLOB PROJECT_CMAKE CONFIGURE_DEPENDS ${GDT_GAME_DIR}/project.cmake)
if(PROJECT_CMAKE)
    include(${PROJECT_CMAKE})
endif()
