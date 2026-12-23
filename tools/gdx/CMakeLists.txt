# Compila el C++ del juego. Lo invoca gdx, que pasa los GDX_*.
cmake_minimum_required(VERSION 3.20)
project(juego C CXX)
set(CMAKE_CXX_STANDARD ${GDX_STD})
include(${CMAKE_CURRENT_SOURCE_DIR}/comun.cmake)

set(GEN ${GDX_JUEGO}/gdx/gen)
set(BIN ${GDX_JUEGO}/gdx/bin)
file(GLOB_RECURSE FUENTES CONFIGURE_DEPENDS ${GEN}/src/*.cpp ${GEN}/src/*.cc ${GEN}/src/*.c)

if(GDX_OBJETIVO STREQUAL "web")
    # Para Emscripten un módulo lateral es un "ejecutable".
    add_executable(juego ${GEN}/registro.cpp ${FUENTES})
    set_target_properties(juego PROPERTIES SUFFIX .wasm)
elseif(GDX_OBJETIVO STREQUAL "ios")
    add_library(juego STATIC ${GEN}/registro.cpp ${FUENTES})
else()
    add_library(juego SHARED ${GEN}/registro.cpp ${FUENTES})
endif()

target_include_directories(juego PRIVATE ${GEN} ${GEN}/src ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/godot-cpp/include ${CMAKE_CURRENT_SOURCE_DIR}/godot-cpp/gen/include ${GDX_INCS})
target_compile_definitions(juego PRIVATE ${GDX_DEFS})
target_precompile_headers(juego PRIVATE $<$<COMPILE_LANGUAGE:CXX>:${GEN}/comun.hpp>)

if(MSVC)
    target_link_libraries(juego PRIVATE ${GDX_CPP}/godot-cpp.lib)
    target_compile_options(juego PRIVATE /wd5030) # atributos de gdx: [[Range(0, 10)]]
else()
    target_link_libraries(juego PRIVATE ${GDX_CPP}/libgodot-cpp.a)
    target_compile_options(juego PRIVATE $<$<CXX_COMPILER_ID:GNU>:-Wno-attributes> $<$<NOT:$<CXX_COMPILER_ID:GNU>>:-Wno-unknown-attributes>)
    if(GDX_TIPO STREQUAL "debug")
        target_compile_options(juego PRIVATE -O0) # lo que importa en debug es recompilar en un suspiro
    elseif(NOT APPLE AND NOT GDX_OBJETIVO STREQUAL "web")
        target_link_options(juego PRIVATE -s -Wl,--gc-sections)
    elseif(GDX_OBJETIVO STREQUAL "macos")
        target_link_options(juego PRIVATE -Wl,-S -Wl,-x -Wl,-dead_strip)
    endif()
    # Solo en release: la libstdc++ estática trae símbolos STB_GNU_UNIQUE, y con ellos Linux
    # no descarga nunca la librería. El hot reload "recargaría" la vieja, sin métodos.
    if(MINGW OR (GDX_OBJETIVO MATCHES "^linux" AND GDX_TIPO STREQUAL "release"))
        target_link_options(juego PRIVATE -static-libgcc -static-libstdc++)
    endif()
    if(MINGW)
        target_link_options(juego PRIVATE -static)
    endif()
endif()

set_target_properties(juego PROPERTIES
    PREFIX "" OUTPUT_NAME juego.${GDX_OBJETIVO}.${GDX_TIPO}
    RUNTIME_OUTPUT_DIRECTORY $<1:${BIN}> LIBRARY_OUTPUT_DIRECTORY $<1:${BIN}>
    ARCHIVE_OUTPUT_DIRECTORY $<1:${CMAKE_BINARY_DIR}>) # .lib de importación y .a de iOS

if(GDX_OBJETIVO STREQUAL "ios")
    set(XCF ${BIN}/juego.ios.${GDX_TIPO}.xcframework)
    add_custom_command(TARGET juego POST_BUILD
        COMMAND libtool -static -o ${CMAKE_BINARY_DIR}/todo.a $<TARGET_FILE:juego> ${GDX_CPP}/libgodot-cpp.a
        COMMAND ${CMAKE_COMMAND} -E rm -rf ${XCF}
        COMMAND xcodebuild -create-xcframework -library ${CMAKE_BINARY_DIR}/todo.a -output ${XCF})
endif()
