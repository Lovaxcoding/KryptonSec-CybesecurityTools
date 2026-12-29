//
// Created by kowalski on 2026-12-29.
//

#ifndef KRYPTONSECCPP_CAESAR_HPP
#define KRYPTONSECCPP_CAESAR_HPP

#include <string>
class CaesarCipher {
private:
    int shift;

public:
    explicit CaesarCipher(int shift);

    std::string encrypt(const std::string& text);
    std::string decrypt(const std::string& text);
};

#endif //KRYPTONSECCPP_CAESAR_HPP