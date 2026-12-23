# Flags que TIENEN que coincidir entre godot-cpp y el juego. Salen de godot-cpp/tools/*.py.
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_VISIBILITY_PRESET hidden)
set(CMAKE_MSVC_RUNTIME_LIBRARY MultiThreaded)

add_compile_definitions(GDEXTENSION NDEBUG
    # El template se compila con deprecated=no (config.py). Sin esto la extensión pide
    # funciones que ahí no existen y no carga: get_godot_version, mem_alloc...
    DISABLE_DEPRECATED)
if(GDX_TIPO STREQUAL "debug")
    add_compile_definitions(DEBUG_ENABLED HOT_RELOAD_ENABLED)
endif()

if(GDX_OBJETIVO STREQUAL "web")
    # threads=no y wasm longjmp: igual que el template (platform/web/detect.py).
    add_compile_definitions(WEB_ENABLED UNIX_ENABLED)
    add_compile_options(-sSIDE_MODULE=1 -sSUPPORT_LONGJMP=wasm)
    add_link_options(-sSIDE_MODULE=1 -sSUPPORT_LONGJMP=wasm -sWASM_BIGINT)
else()
    add_compile_definitions(THREADS_ENABLED)
endif()
if(GDX_OBJETIVO MATCHES "^linux")
    add_compile_definitions(LINUX_ENABLED UNIX_ENABLED)
elseif(GDX_OBJETIVO MATCHES "^windows")
    add_compile_definitions(WINDOWS_ENABLED NOMINMAX)
elseif(GDX_OBJETIVO MATCHES "^android")
    add_compile_definitions(ANDROID_ENABLED UNIX_ENABLED)
elseif(GDX_OBJETIVO STREQUAL "macos")
    add_compile_definitions(MACOS_ENABLED UNIX_ENABLED)
elseif(GDX_OBJETIVO STREQUAL "ios")
    add_compile_definitions(IOS_ENABLED UNIX_ENABLED)
endif()

if(MSVC)
    add_compile_definitions(TYPED_METHOD_BIND _HAS_EXCEPTIONS=0)
    add_compile_options(/utf-8 /Zc:__cplusplus /bigobj)
    string(REPLACE "/EHsc" "" CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS}")
else()
    add_compile_options(-fno-exceptions -ffunction-sections -fdata-sections)
    if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
        # Sin esto Linux no descarga nunca la librería y el hot reload no recarga nada.
        add_compile_options(-fno-gnu-unique)
    endif()
endif()
