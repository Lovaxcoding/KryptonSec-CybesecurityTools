#include <iostream>
#include <string>
#include <limits>
#include "banner.hpp"
#include "base64.hpp"

int main() {
    std::string input;
    int choice{};

    displayBanner();

    std::cout << "\n[1] Encode\n";
    std::cout << "[2] Decode\n";
    std::cout << "[>] Choisir une option : ";

    std::cin >> choice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    switch (choice) {
        case 1:
            std::cout << "[>] Entrer le plainText : ";
            std::getline(std::cin, input);

            std::cout << "[+] Ciphertext : " << encode(input) << '\n';
            break;

        case 2:
            std::cout << "[>] Entrer le ciphertext : ";
            std::getline(std::cin, input);

            std::cout << "[+] PlainText : " << decode(input) << '\n';
            break;

        default:
            std::cout << "[-] Option invalide.\n";
            break;
    }

    return 0;
}