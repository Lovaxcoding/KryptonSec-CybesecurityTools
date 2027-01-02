#ifndef KRYPTONSEC_FILE_IDENTIFIER_HPP
#define KRYPTONSEC_FILE_IDENTIFIER_HPP

#include <vector>
#include "file_result.hpp"

std::vector<FileResult> identifyFile(
    const std::vector<unsigned char>& header
);

#endif