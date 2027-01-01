//
// Created by kowalski on 2026-12-31.
//

#ifndef KRYPTONSECCPP_HASH_PATTERNS_HPP
#define KRYPTONSECCPP_HASH_PATTERNS_HPP
#include <string>
bool isHexadecimal(const std::string& hash);
bool isMD5(const std::string& hash);
bool isSHA1(const std::string& hash);
bool isSHA256(const std::string& hash);
bool isSHA224(const std::string& hash);
bool isSHA384(const std::string& hash);
bool isSHA512(const std::string& hash);
bool isBcrypt(const std::string& hash);
#endif //KRYPTONSECCPP_HASH_PATTERNS_HPP