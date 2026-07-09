cmake_minimum_required(VERSION 3.12)
project(HybridCompressor LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/O2 /LTGC)
else()
    add_compile_options(-O3 -flto)
endif()

include_directories(src)
file(GLOB SOURCES "src/*.cpp")
add_executable(hybrid_compress ${SOURCES})