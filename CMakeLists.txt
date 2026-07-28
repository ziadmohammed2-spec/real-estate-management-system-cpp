cmake_minimum_required(VERSION 3.16)
project(real_estate_management_system LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(real_estate_system src/main.cpp)

if(MSVC)
    target_compile_options(real_estate_system PRIVATE /W4)
else()
    target_compile_options(real_estate_system PRIVATE -Wall -Wextra -Wpedantic)
endif()
