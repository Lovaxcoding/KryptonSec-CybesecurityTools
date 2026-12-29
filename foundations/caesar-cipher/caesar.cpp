//
// Created by kowalski on 2026-12-29.
//

#include "caesar.hpp"
#include <string>

CaesarCipher::CaesarCipher(int shift)
    : shift(((shift % 26) + 26) % 26) {
}
std::string CaesarCipher::encrypt(const std::string& text) {
    std::string result = "";

    //si c'est un alphabet
    for (std::size_t i = 0; i < text.length(); i++) {

        int position;

        if ( text[i] >= 'A' && text[i] <= 'Z') {
                position =  ((text[i] - 'A') + shift) % 26;
                result+= 'A' + position;
        }
        else if (text[i] >= 'a' && text[i] <= 'z') {
            position =  ((text[i] - 'a') + shift) % 26;
            result+= 'a' + position;
        }
        else {
            result+=text[i];
        }
    }
    return result;
}
std::string CaesarCipher::decrypt(const std::string& text) {
    std::string result = "";

    //si c'est un alphabet
    for (std::size_t i = 0; i < text.length(); i++) {

        int position;

        if ( text[i] >= 'A' && text[i] <= 'Z') {
            position =  ((text[i] - 'A') - shift) % 26;
            int buff = ((position % 26) + 26) % 26;
            result+=  'A' + buff ;
        }
        else if (text[i] >= 'a' && text[i] <= 'z') {
            position =  ((text[i] - 'a') - shift) % 26;
            int buff = ((position % 26) + 26) % 26;
            result+= 'a' + buff ;
        }
        else {
            result+=text[i];
        }
    }
    return result;
}
