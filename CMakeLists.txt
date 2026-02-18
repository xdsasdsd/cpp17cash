cmake_minimum_required(VERSION 3.14)
project(cpp17database LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Библиотека кэша
add_library(cache
        src/cache.cpp
)

target_include_directories(cache PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Исполняемый файл-пример
add_executable(cpp17database main.cpp)
target_link_libraries(cpp17database PRIVATE cache)