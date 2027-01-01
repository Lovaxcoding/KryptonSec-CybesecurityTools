cmake_minimum_required(VERSION 3.20)

project(KryptonSecCPP
        VERSION 1.0
        LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_subdirectory(foundations/caesar-cipher)
add_subdirectory(foundations/base64)
add_subdirectory(foundations/hash-identifier)

add_executable(KryptonSec
        main.cpp
)

target_link_libraries(KryptonSec PRIVATE
        Qt6::Widgets
        caesar_core
        base64_core
        hashidentifier_core
)

