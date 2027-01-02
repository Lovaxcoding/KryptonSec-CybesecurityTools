//
// Created by kowalski on 2027-01-02.
//

#include "file_identifier.hpp"
#include "file_signatures.hpp"

std::vector<FileResult> identifyFile(
    const std::vector<unsigned char>& header
) {
    std::vector<FileResult> results;

    const auto& signatures = getFileSignatures();

    for (const auto& signature : signatures) {

        if (header.size() < signature.bytes.size()) {
            continue;
        }

        bool match = true;

        for (std::size_t i = 0; i < signature.bytes.size(); i++) {
            if (header[i] != signature.bytes[i]) {
                match = false;
                break;
            }
        }
        if (match) {
            results.push_back({
                signature.name,
                signature.description
            });
        }

    }

    return results;
}