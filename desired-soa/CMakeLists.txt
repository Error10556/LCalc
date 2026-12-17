cmake_minimum_required(VERSION 4.0.0)

set(CACHE{CMAKE_CXX_FLAGS_DEBUG} TYPE STRING VALUE "-glldb -fstandalone-debug -O0")
set(CACHE{CMAKE_CXX_FLAGS_COVERAGE} TYPE STRING VALUE "-O0 --coverage")
set(CACHE{CMAKE_CXX_FLAGS_BUILDPROFILE} TYPE STRING VALUE "-O3 -ftime-report -ftime-report-details")
set(CACHE{CMAKE_CXX_FLAGS_DEVSETUP} TYPE STRING VALUE "-Werror")

if (CMAKE_BUILD_TYPE STREQUAL Release)
    set(CACHE{CMAKE_CXX_CPPCHECK} TYPE STRING VALUE "cppcheck")
endif()

if (CMAKE_BUILD_TYPE STREQUAL Debug)
    set(CACHE{CMAKE_CXX_COMPILER} TYPE STRING FORCE VALUE "clang++")
endif()

if (CMAKE_BUILD_TYPE STREQUAL Coverage)
    set(CACHE{CMAKE_CXX_COMPILER} TYPE STRING FORCE VALUE "g++")
endif()

project(LCalc_SOA LANGUAGES CXX)

if (${CMAKE_BUILD_TYPE} STREQUAL "DevSetup")
    set(CACHE{CMAKE_EXPORT_COMPILE_COMMANDS} TYPE BOOL FORCE VALUE ON)
endif()


add_library(lang_options INTERFACE)
target_compile_options(lang_options INTERFACE -Wall -Wextra)
target_compile_features(lang_options INTERFACE cxx_std_20)

add_executable(main main.cpp ast.cpp printer-common.cpp classic-pretty-printer.cpp astlib-debug.cpp
               single-vector-memory-resource.cpp)
add_subdirectory(astinst)
if (NOT ${CMAKE_BUILD_TYPE} STREQUAL "DevSetup")
    target_precompile_headers(main PRIVATE astlib.hpp ast.hpp)
endif()
target_link_libraries(main PRIVATE lang_options)

include(CTest)
if (BUILD_TESTING)
    add_executable(astlib-storage-test astlib-storage-test.cpp single-vector-memory-resource.cpp
                   astlib-debug.cpp)
    target_link_libraries(astlib-storage-test PRIVATE lang_options)
    add_test(NAME astlib-storage COMMAND astlib-storage-test)
endif()
