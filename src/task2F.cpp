#include <iostream>
#include "default.h"
#include "task2.h"

bool isValidSim(char c) {
    return c == '.' || c == '!' || c == '?' || c == ':' || c == ';' ||
           c == '"' || c == '\'' || c == '(' || c == ')' || c == '-' || c == ',';
}

bool isVowel(char c) {
    unsigned char uc = static_cast<unsigned char>(c);

    // гласные в Windows-1251
    switch (uc) {
        case 0xC0: // А
        case 0xC5: // Е
        case 0xC8: // И
        case 0xCE: // О
        case 0xD3: // У
        case 0xDB: // Ы
        case 0xDD: // Э
        case 0xDE: // Ю
        case 0xDF: // Я
        case 0xA8: // Ё
        case 0xE0: // а
        case 0xE5: // е
        case 0xE8: // и
        case 0xEE: // о
        case 0xF3: // у
        case 0xFB: // ы
        case 0xFD: // э
        case 0xFE: // ю
        case 0xFF: // я
        case 0xB8: // ё
            return true;
        default:
            return false;
    }
}

bool validInput2(const char* user_input, int length) {
    if (user_input == nullptr || length <= 0) return false;

    for (int i = 0; i < length; i++) {
        char c = user_input[i];

        if (isRusLetter(c)) {
            continue;
        }

        if (!isNum(c) && !isSpace(c) && !isValidSim(c)) {
            return false;
        }
    }
    return true;
}

void task2() {
    std::cout << "Task 2: Count vowels and consonants." << std::endl;
    std::cout << "Only Russian letters, numbers, spaces and punctuation allowed." << std::endl;
    const int SIZE = 256;

    while (true) {
        std::cout << "Enter text: ";

        char* user_input = new char[SIZE];
        int length = 0;
        UserInput(user_input, SIZE, length);

        if (length == 0) {
            std::cout << "Empty input. Please try again.\n";
            delete[] user_input;
            continue;
        }

        if (!validInput2(user_input, length)) {
            std::cout << "Invalid input. Only Russian letters, numbers, spaces and punctuation allowed." << std::endl;
            delete[] user_input;
            continue;
        }

        int vowels = 0;
        int consonants = 0;

        for (int i = 0; i < length; i++) {
            char c = user_input[i];
            if (isRusLetter(c)) {
                if (isVowel(c)) {
                    vowels++;
                } else {
                    consonants++;
                }
            }
        }

        std::cout << "\tResults" << std::endl;
        std::cout << "Vowels: " << vowels << std::endl;
        std::cout << "Consonants: " << consonants << std::endl;

        if (vowels > consonants) {
            std::cout << "More vowels than consonants." << std::endl;
        } else if (consonants > vowels) {
            std::cout << "More consonants than vowels." << std::endl;
        } else if (vowels == 0 && consonants == 0) {
            std::cout << "No letters found in the text." << std::endl;
        } else {
            std::cout << "Equal number of vowels and consonants." << std::endl;
        }

        delete[] user_input;
        break;
    }
}
