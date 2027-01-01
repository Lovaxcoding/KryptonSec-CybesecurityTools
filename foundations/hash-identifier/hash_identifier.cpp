//
// Created by kowalski on 2026-12-31.
//
#include <vector>
#include "hash_patterns.hpp"
#include "hash_identifier.hpp"

std::vector<HashResult> identifyHash(const std::string& hash) {
    std::vector<HashResult> results;
    if (isMD5(hash)) {
        results.push_back({
            "MD5",
            "Message Digest Algorithm 5 with Hexadecimal format"
        });
    }
    if (isBcrypt(hash)) {
        results.push_back({"Bcrypt", "Password Hashing Function"});
    }
    if (isSHA1(hash)) {
        results.push_back({
            "SHA-1",
            "Secure Hash Algorithm 1"
        });
    }

    if (isSHA256(hash)) {
        results.push_back({
            "SHA-256",
            "Secure Hash Algorithm 256"
        });
    }
    if (isSHA224(hash)) {
        results.push_back({
            "SHA-224",
            "Secure Hash Algorithm 224"
        });
    }

    if (isSHA384(hash)) {
        results.push_back({
            "SHA-384",
            "Secure Hash Algorithm 384"
        });
    }
    if (isSHA512(hash)) {
        results.push_back({
            "SHA-512",
            "Secure Hash Algorithm 512"
        });
    }

    return results;

}