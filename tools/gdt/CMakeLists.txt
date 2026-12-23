# Compila el C++ del juego. Lo invoca gdt, que pasa los GDT_*.
cmake_minimum_required(VERSION 3.20)
project(game C CXX)
set(CMAKE_CXX_STANDARD ${GDT_STD})
include(${CMAKE_CURRENT_SOURCE_DIR}/comun.cmake)

set(GEN ${GDT_JUEGO}/gdt/gen)
set(BIN ${GDT_JUEGO}/gdt/bin)
file(GLOB_RECURSE FUENTES CONFIGURE_DEPENDS ${GEN}/bind/*.cpp ${GEN}/src/*.cpp ${GEN}/src/*.cc ${GEN}/src/*.cxx ${GEN}/src/*.c)

if(GDT_OBJETIVO STREQUAL "web")
    # Para Emscripten un módulo lateral es un "ejecutable".
    add_executable(game ${GEN}/register.cpp ${FUENTES})
    set_target_properties(game PROPERTIES SUFFIX .wasm)
elseif(GDT_OBJETIVO STREQUAL "ios")
    add_library(game STATIC ${GEN}/register.cpp ${FUENTES})
else()
    add_library(game SHARED ${GEN}/register.cpp ${FUENTES})
endif()

target_include_directories(game PRIVATE ${GEN} ${GEN}/src ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/godot-cpp/include ${CMAKE_CURRENT_SOURCE_DIR}/godot-cpp/gen/include ${GDT_INCS} ${GDT_FUENTES})
target_compile_definitions(game PRIVATE ${GDT_DEFS})
if(GDT_AUTO) # [cpp] auto_includes: delante de cada fichero del juego
    target_precompile_headers(game PRIVATE $<$<COMPILE_LANGUAGE:CXX>:${GEN}/common.hpp>)
endif()

if(MSVC)
    target_link_libraries(game PRIVATE ${GDT_CPP}/godot-cpp.lib)
    target_compile_options(game PRIVATE /wd5030) # atributos de gdt: [[Range(0, 10)]]
else()
    target_link_libraries(game PRIVATE ${GDT_CPP}/libgodot-cpp.a)
    target_compile_options(game PRIVATE $<$<CXX_COMPILER_ID:GNU>:-Wno-attributes> $<$<NOT:$<CXX_COMPILER_ID:GNU>>:-Wno-unknown-attributes>)
    if(GDT_TIPO STREQUAL "debug")
        target_compile_options(game PRIVATE -O0) # lo que importa en debug es recompilar en un suspiro
    elseif(NOT APPLE AND NOT GDT_OBJETIVO STREQUAL "web")
        target_link_options(game PRIVATE -s -Wl,--gc-sections)
    elseif(GDT_OBJETIVO STREQUAL "macos")
        target_link_options(game PRIVATE -Wl,-S -Wl,-x -Wl,-dead_strip)
    endif()
    # Solo en release: la libstdc++ estática trae símbolos STB_GNU_UNIQUE, y con ellos Linux
    # no descarga nunca la librería. El hot reload "recargaría" la vieja, sin métodos.
    if(MINGW OR (GDT_OBJETIVO MATCHES "^linux" AND GDT_TIPO STREQUAL "release"))
        target_link_options(game PRIVATE -static-libgcc -static-libstdc++)
    endif()
    if(MINGW)
        target_link_options(game PRIVATE -static)
    endif()
endif()

set_target_properties(game PROPERTIES
    PREFIX "" OUTPUT_NAME game.${GDT_OBJETIVO}.${GDT_TIPO}
    RUNTIME_OUTPUT_DIRECTORY $<1:${BIN}> LIBRARY_OUTPUT_DIRECTORY $<1:${BIN}>
    ARCHIVE_OUTPUT_DIRECTORY $<1:${CMAKE_BINARY_DIR}>) # .lib de importación y .a de iOS

if(GDT_OBJETIVO STREQUAL "ios")
    set(XCF ${BIN}/game.ios.${GDT_TIPO}.xcframework)
    add_custom_command(TARGET game POST_BUILD
        COMMAND libtool -static -o ${CMAKE_BINARY_DIR}/todo.a $<TARGET_FILE:game> ${GDT_CPP}/libgodot-cpp.a
        COMMAND ${CMAKE_COMMAND} -E rm -rf ${XCF}
        COMMAND xcodebuild -create-xcframework -library ${CMAKE_BINARY_DIR}/todo.a -output ${XCF})
endif()
