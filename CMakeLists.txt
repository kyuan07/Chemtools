cmake_minimum_required(VERSION 3.26)
project(Chemtools CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# all .cpp files in src/ are picked up automatically
file(GLOB SOURCES CONFIGURE_DEPENDS src/*.cpp)
list(FILTER SOURCES EXCLUDE REGEX "(main|bindings)\\.cpp$")   # shared code only
if(SKBUILD)
    find_package(Python 3.10 REQUIRED COMPONENTS Interpreter Development.Module)
    find_package(nanobind CONFIG REQUIRED)
    nanobind_add_module(_core ${SOURCES} src/python_bindings.cpp)
    target_include_directories(_core PRIVATE include)
    install(TARGETS _core LIBRARY DESTINATION chemtools)
    install(FILES  data/stock_densities.json DESTINATION chemtools/data)
else()

if(EMSCRIPTEN)
    add_executable(chemtools ${SOURCES} src/bindings.cpp)
else()
    add_executable(chemtools ${SOURCES} src/main.cpp)
endif()

target_include_directories(chemtools PRIVATE include)
target_compile_options(chemtools PRIVATE -Wall -Wextra -Wshadow)

# std::print on Windows (MinGW) needs this extra library
if(MINGW)
    target_link_libraries(chemtools PRIVATE stdc++exp)
endif()

# keep data/ in the build folder up to date on every build
add_custom_target(copy_data ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
            ${CMAKE_SOURCE_DIR}/data ${CMAKE_BINARY_DIR}/data
    VERBATIM)

if(EMSCRIPTEN)
    # your main.cpp uses try/catch; Emscripten turns exception catching OFF by default
    target_compile_options(chemtools PRIVATE -fexceptions)
    target_link_options(chemtools PRIVATE
        -fexceptions
        -lembind   # needed for EMSCRIPTEN_BINDINGS in bindings.cpp
        # bake data/ into the binary's virtual filesystem at /data,
        # so "data/stock_densities.json" still resolves (cwd is "/")
        -sMODULARIZE
        -sEXPORT_ES6
        -sEXPORT_NAME=createChemtools
        "--embed-file=${CMAKE_SOURCE_DIR}/data@/data")
    # uncomment to get a browser page instead of a Node script:
    # set(CMAKE_EXECUTABLE_SUFFIX ".html")
endif()
endif()