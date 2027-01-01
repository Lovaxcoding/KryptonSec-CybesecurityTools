
add_library(hashidentifier_core STATIC
        hash_identifier.cpp
        hash_patterns.cpp
        hash_result.cpp
)

target_include_directories(hashidentifier_core
        PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_executable(hash-identifier
        main.cpp
)

target_link_libraries(hash-identifier
        PRIVATE
        hashidentifier_core
)
