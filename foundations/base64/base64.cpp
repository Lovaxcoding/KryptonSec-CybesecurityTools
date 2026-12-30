//
// Created by kowalski on 2026-12-29.
//

#include "base64.hpp"
#include <string>
#include <iostream>

const std::string alphabet =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
    "abcdefghijklmnopqrstuvwxyz"
    "0123456789+/";

// ALGORITHME DE DECALAGE
// int i0 = a >> 2;
//
// int i1 = ((a & 0x03) << 4) | (b >> 4);
//
// int i2 = ((b & 0x0F) << 2) | (c >> 6);
//
// int i3 = c & 0x3F;
std::string encode(const std::string &input) {
    std::string result = "";
    for (size_t i = 0; i < input.length(); i+=3) {
        if (input.length() - i >= 3) {
            unsigned char a = input[i];
            unsigned char b = input[i+1];
            unsigned char c = input[i+2];
            int i0 = a >> 2;
            result += alphabet[i0];
            int i1 = ((a & 0x03) << 4) | (b >> 4);
            result += alphabet[i1];
            int i2 = ((b & 0x0F) << 2) | (c >> 6);
            result += alphabet[i2];
            int i3 = c & 0x3F;
            result += alphabet[i3];
        }
        else if (input.length() - i == 2 ) {
            //16 bits
            unsigned char a = input[i];
            unsigned char b = input[i+1];
            int i0 = a >> 2;
            result += alphabet[i0];
            int i1 = ((a & 0x03) << 4) | (b >> 4);
            result += alphabet[i1];
            // remplir de 0 avec avec le shift
            int i2 = ((b & 0x0F) << 2);
            result += alphabet[i2];
            result += "=";
        }
        else if (input.length() -i == 1) {
            //16 bits
            unsigned char a = input[i];
            int i0 = a >> 2;
            result += alphabet[i0];
           int i1 = ((a & 0x03) << 4);
                      result += alphabet[i1];
                      result += "==";
                  }


              }
              return result;
          }

std::string decode(const std::string &input) {
    std::string result;

    // La longueur doit être un multiple de 4.
    if (input.length() % 4 != 0) {
        return "Erreur : longueur Base64 invalide";
    }

    for (size_t i = 0; i < input.length(); i += 4) {

        // Récupérer les indices des deux premiers caractères.
        size_t i0 = alphabet.find(input[i]);
        size_t i1 = alphabet.find(input[i + 1]);

        // Les deux premiers caractères doivent appartenir à l'alphabet.
        if (i0 == std::string::npos || i1 == std::string::npos) {
            return "Erreur : caractère Base64 invalide";
        }

        // Reconstruire le premier octet.
        unsigned char a = (i0 << 2) | (i1 >> 4);
        result += a;

        // CAS 1 : deux caractères de padding (QQ==).
        if (input[i + 2] == '=' && input[i + 3] == '=') {

            // Le padding doit être dans le dernier quartet.
            if (i + 4 != input.length()) {
                return "Erreur : padding mal placé";
            }

            continue;
        }

        // Le troisième caractère ne doit pas être '=' ici.
        if (input[i + 2] == '=') {
            return "Erreur : padding invalide";
        }

        size_t i2 = alphabet.find(input[i + 2]);

        if (i2 == std::string::npos) {
            return "Erreur : caractère Base64 invalide";
        }

        // Reconstruire le deuxième octet.
        unsigned char b = ((i1 & 0x0F) << 4) | (i2 >> 2);
        result += b;

        // CAS 2 : un seul caractère de padding (QUI=).
        if (input[i + 3] == '=') {

            // Le padding doit être dans le dernier quartet.
            if (i + 4 != input.length()) {
                return "Erreur : padding mal placé";
            }

            continue;
        }

        size_t i3 = alphabet.find(input[i + 3]);

        if (i3 == std::string::npos) {
            return "Erreur : caractère Base64 invalide";
        }

        // CAS 3 : aucun padding (TWFu).
        unsigned char c = ((i2 & 0x03) << 6) | i3;
        result += c;
    }

    return result;
}
