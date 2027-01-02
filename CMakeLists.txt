cmake_minimum_required(VERSION 3.20)

project(KryptonSecCPP
        VERSION 1.0
        LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Active le support Qt (automoc, autouic, autorcc)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Network)

add_subdirectory(foundations/caesar-cipher)
add_subdirectory(foundations/base64)
add_subdirectory(foundations/hash-identifier)
add_subdirectory(foundations/file-identifier)

add_executable(KryptonSec
        main.cpp
)

target_link_libraries(KryptonSec PRIVATE
        Qt6::Widgets
        Qt6::Network
        caesar_core
        base64_core
        hashidentifier_core
        fileidentifier_core
)