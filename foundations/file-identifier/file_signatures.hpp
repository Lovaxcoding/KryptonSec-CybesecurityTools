#ifndef KRYPTONSEC_FILE_SIGNATURES_HPP
#define KRYPTONSEC_FILE_SIGNATURES_HPP

#include <string>
#include <vector>

struct FileSignature {
    std::string name;
    std::string description;
    std::vector<unsigned char> bytes;
};

const std::vector<FileSignature>& getFileSignatures();

#endif