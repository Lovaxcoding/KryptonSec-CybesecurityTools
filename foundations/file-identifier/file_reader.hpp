#ifndef KRYPTONSEC_FILE_READER_HPP
#define KRYPTONSEC_FILE_READER_HPP

#include <string>
#include <vector>

bool readFileHeader(
    const std::string& path,
    std::vector<unsigned char>& header,
    std::size_t maxBytes = 16
);

#endif