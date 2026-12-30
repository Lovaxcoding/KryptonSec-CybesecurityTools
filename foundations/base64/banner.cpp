//
// Created by kowalski on 2026-12-29.
//

#include "banner.hpp"

#include <iostream>

void displayBanner() {
    std::cout << "\033[31m";

    std::cout << R"(
 ____                  __   __
| __ )  __ _ ___  ___  |  \/  | ___
|  _ \ / _` / __|/ _ \ | |\/| |/ _ \
| |_) | (_| \__ \  __/ | |  | |  __/
|____/ \__,_|___/\___| |_|  |_|\___|

)";

    std::cout << "\033[0m";

    std::cout << "========================================\n";
    std::cout << "        BASE64 ENCODER / DECODER\n";
    std::cout << "========================================\n";
    std::cout << "  Binary-to-text encoding utility\n";
    std::cout << "========================================\n\n";
}
