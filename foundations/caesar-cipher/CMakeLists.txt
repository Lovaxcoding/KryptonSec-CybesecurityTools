
# Core library: Caesar Cipher algorithm
add_library(caesar_core STATIC
        caesar.cpp
        caesar.hpp
)

target_include_directories(caesar_core PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

# CLI application
add_executable(caesar-cipher
        main.cpp
        banner.cpp
        banner.hpp
        menu.cpp
        menu.hpp
)

target_link_libraries(caesar-cipher PRIVATE
        caesar_core
)
