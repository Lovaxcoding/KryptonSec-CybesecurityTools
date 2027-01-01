//
// Created by kowalski on 2026-12-31.
//

#include "hash_patterns.hpp"
#include <regex>
bool isHexadecimal(const std::string& hash) {
    const std::regex pattern(R"(^[0-9a-fA-F]+$)");

    return std::regex_match(hash, pattern);
}


bool isMD5(const std::string& hash) {
    return hash.length() == 32 && isHexadecimal(hash);
}

bool isBcrypt(const std::string& hash) {
    const std::regex pattern(R"(^\$2[aby]\$\d{2}\$[./A-Za-z0-9]{53}$)");

    return std::regex_match(hash, pattern);
}

bool isSHA1(const std::string& hash) {
    return hash.length() == 40 && isHexadecimal(hash);
}

bool isSHA224(const std::string &hash) {
    return hash.length() == 56 && isHexadecimal(hash);
}
bool isSHA384(const std::string &hash) {
    return hash.length() == 96 && isHexadecimal(hash);
}

bool isSHA256(const std::string& hash) {
    return hash.length() == 64 && isHexadecimal(hash);
}
bool isSHA512(const std::string &hash) {
    return hash.length() == 128 && isHexadecimal(hash);
}


