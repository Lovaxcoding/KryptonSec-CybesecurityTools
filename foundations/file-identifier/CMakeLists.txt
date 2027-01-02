add_library(fileidentifier_core STATIC
        file_reader.cpp
        file_signatures.cpp
        file_identifier.cpp
)

target_include_directories(fileidentifier_core PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)