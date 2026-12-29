//
// Created by kowalski on 2026-12-29.
//

#include "menu.hpp"
#include <iostream>
#include <limits>
#include <string>
#include "caesar.hpp"

static int getkey() {
    int key;
    std::cout << "Entrer la clé de rotation : ";
    std::cin >> key;
    return key;
}
void menu() {
    int choices;
    int key;
    std::string input {};
    std::string output {};
    std::cout << "=========MENU=========\n1 - Dechiffrer\n2 - Chiffrer\n\n[>] Entrer votre choix : ";
    std::cin >> choices;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    switch (choices) {
        case 1: {
            std::cout << "Entrez le ciphertext : " ;
            std::getline(std::cin, input);
            key = getkey();
            CaesarCipher cipher(key);
            output = cipher.decrypt(input);
            std::cout << "[+]Ciphertext : " << input << std::endl;
            std::cout << "[+]PlainText : " << output << std::endl;
            break;
        }


        case 2: {
            std::cout << "Entrez le plaintext : " ;
            std::getline(std::cin, input);
            key = getkey();
            CaesarCipher cipher(key);
            output = cipher.encrypt(input);
            std::cout << "[+]Plaintext : " << input << std::endl;
            std::cout << "[+]Ciphertext : " << output << std::endl;
            break;
        }

        default:
            std::cout << "[!]Verifier votre entrée !";
            break;
    }
}
