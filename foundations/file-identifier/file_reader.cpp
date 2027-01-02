#include "file_reader.hpp"
#include <fstream>

bool readFileHeader(
    const std::string& path,
    std::vector<unsigned char>& header,
    std::size_t maxBytes
) {
    header.clear();
    std::ifstream file(path, std::ios::binary);

    if (!file) {
        return false;
    }

    header.resize(maxBytes);

    file.read(
        reinterpret_cast<char*>(header.data()),
        static_cast<std::streamsize>(header.size())
    );

    const std::streamsize bytesRead = file.gcount();

    if (file.bad()) {
        header.clear();
        return false;
    }

    header.resize(static_cast<std::size_t>(bytesRead));

    return true;
}