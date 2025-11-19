#include <iostream>
#include <limits>
#include "default.h"

bool isSpace(int c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

bool isNum(int c) {
    return c >= '0' && c <= '9';
}

bool isRusLetter(char c) {
    unsigned char uc = static_cast<unsigned char>(c);
    // Русские буквы в Windows-1251: А-Я а-я Ё ё
    return (uc >= 0xC0 && uc <= 0xDF) ||  // А-Я
           (uc >= 0xE0 && uc <= 0xFF) ||  // а-я
           (uc == 0xA8) || (uc == 0xB8);  // Ё ё
}

void clearInputBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int stringLength(const char* str) {
    if (str == nullptr) return 0;
    int length = 0;
    while (str[length] != '\0') {
        length++;
    }
    return length;
}

void UserInput(char* user_input, int SIZE, int& length) {
    int i = 0;
    int c;

    while (i < SIZE - 1 && (c = getchar()) != '\n' && c != EOF) {
        user_input[i++] = static_cast<char>(c);
    }
    user_input[i] = '\0';
    length = i;

    if (i == SIZE - 1 && c != '\n' && c != EOF) {
        while ((c = getchar()) != '\n' && c != EOF);
    }
}

void checkInputChoice(int& choice) {
    std::cout << "1. Task 1 - Sort numbers." << std::endl;
    std::cout << "2. Task 2 - Count letters." << std::endl;
    std::cout << "3. Task 3 - Check symmetric strings." << std::endl;
    std::cout << "0. EXIT." << std::endl;
    std::cout << "Enter your choice: ";

    while (true) {
        std::string input;
        std::getline(std::cin, input);

        if (std::cin.eof()) {
            choice = 0;
            return;
        }

        while (!input.empty() && isSpace(input.front()))
            input.erase(input.begin());
        while (!input.empty() && isSpace(input.back()))
            input.pop_back();

        if (input.length() != 1) {
            std::cout << "Enter only one digit (0, 1, 2, or 3)." << std::endl;
            continue;
        }

        char ch = input[0];
        if (ch >= '0' && ch <= '3') {
            choice = ch - '0';
            break;
        } else {
            std::cout << "Invalid choice. Enter 0, 1, 2, or 3." << std::endl;
        }
    }
}