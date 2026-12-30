
# Core library: Base64 algorithm
add_library(base64_core STATIC
        base64.cpp
        base64.hpp
)

target_include_directories(base64_core PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

# CLI application
add_executable(base64
        main.cpp
        banner.cpp
        banner.hpp
)

target_link_libraries(base64 PRIVATE
        base64_core
)
