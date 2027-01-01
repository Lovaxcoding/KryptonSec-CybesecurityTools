//
// Created by kowalski on 2026-12-31.
//

#include <iostream>
#include <string>
#include "hash_identifier.hpp"

#include "hash_patterns.hpp"

int main() {
    std::string hash;

    std::cout << "[>] Enter hash: ";
    std::getline(std::cin, hash);

    std::vector<HashResult> results = identifyHash(hash);

    for (const HashResult& result : results) {
        std::cout << "Algorithm: " << result.name << '\n';
        std::cout << "Description: " << result.description << '\n';
    }
}
