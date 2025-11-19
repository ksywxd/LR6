#include <iostream>
#include "default.h"
#include "task3.h"

bool isSymmetric(const char* str, int length) {
    if (str == nullptr || length <= 0) return false;
    if (length == 1) return true;

    // строка без пробелов
    char* temp = new char[length + 1];
    int temp_len = 0;

    for (int i = 0; i < length; i++) {
        if (!isSpace(str[i])) {
            temp[temp_len++] = str[i];
        }
    }
    temp[temp_len] = '\0';

    //строка пуста - симметрична
    if (temp_len == 0) {
        delete[] temp;
        return true;
    }

    bool result = true;
    int left = 0;
    int right = temp_len - 1;

    while (left < right) {
        if (temp[left] != temp[right]) {
            result = false;
            break;
        }
        left++;
        right--;
    }

    delete[] temp;
    return result;
}

void processStrings(char** strings, int string_count, int* results) {
    if (strings == nullptr || results == nullptr || string_count <= 0) return;

    for (int i = 0; i < string_count; i++) {
        if (strings[i] != nullptr) {
            int length = stringLength(strings[i]);
            results[i] = isSymmetric(strings[i], length) ? 1 : 0;
        } else {
            results[i] = 0;
        }
    }
}

void printStringResults(char** strings, const int* results, int string_count) {
    if (strings == nullptr || results == nullptr || string_count <= 0) return;

    std::cout << "\nResults:" << std::endl;
    for (int i = 0; i < string_count; i++) {
        if (strings[i] != nullptr) {
            std::cout << "String \"" << strings[i] << "\" is "
                      << (results[i] ? "SYMMETRIC" : "NOT SYMMETRIC") << std::endl;
        }
    }
}

void freeStringArray(char** arr, int size) {
    if (arr == nullptr) return;

    for (int i = 0; i < size; i++) {
        if (arr[i] != nullptr) {
            delete[] arr[i];
            arr[i] = nullptr;
        }
    }
    delete[] arr;
}

bool validInput3(const char* user_input, int length) {
    if (user_input == nullptr || length <= 0) return false;

    for (int i = 0; i < length; i++) {
        char c = user_input[i];
        if (c == ' ') {
            continue;
        }
        else if (isRusLetter(c)) {
            continue;
        }
        else {
            return false;
        }
    }
    return true;
}

void task3() {
    std::cout << "Task 3: Check symmetric strings." << std::endl;
    std::cout << "Only Russian letters and spaces allowed." << std::endl;

    const int MAX_STRING_LENGTH = 256;
    const int MAX_STRINGS = 10;
    const int INPUT_SIZE = 10;

    while (true) {
        std::cout << "Enter number of strings (1-" << MAX_STRINGS << "): ";

        char input[INPUT_SIZE];
        int input_length = 0;
        UserInput(input, INPUT_SIZE, input_length);

        if (input_length == 0) {
            std::cout << "Empty input." << std::endl;
            continue;
        }

        bool valid_number = true;
        for (int i = 0; i < input_length; i++) {
            if (!isNum(input[i]) && !isSpace(input[i])) {
                valid_number = false;
                break;
            }
        }

        if (!valid_number) {
            std::cout << "Invalid input. Enter a number." << std::endl;
            continue;
        }

        int string_count = 0;
        for (int i = 0; i < input_length; i++) {
            if (isNum(input[i])) {
                string_count = string_count * 10 + (input[i] - '0');
            }
        }

        if (string_count < 1 || string_count > MAX_STRINGS) {
            std::cout << "Enter a number between 1 and " << MAX_STRINGS << std::endl;
            continue;
        }

        char** strings = new char*[string_count](); // Инициализируем нулями
        std::cout << "Enter " << string_count << " strings:" << std::endl;

        bool all_strings_valid = true;
        for (int i = 0; i < string_count; i++) {
            strings[i] = new char[MAX_STRING_LENGTH];
            std::cout << "String " << (i + 1) << ": ";

            int current_length = 0;
            UserInput(strings[i], MAX_STRING_LENGTH, current_length);

            if (current_length == 0) {
                std::cout << "Empty string. Try again." << std::endl;
                all_strings_valid = false;
                break;
            }

            if (!validInput3(strings[i], current_length)) {
                std::cout << "Invalid input. Only Russian letters and spaces allowed." << std::endl;
                all_strings_valid = false;
                break;
            }
        }

        if (!all_strings_valid) {
            freeStringArray(strings, string_count);
            continue;
        }

        // проверка на симметричность
        int* results = new int[string_count];
        processStrings(strings, string_count, results);

        printStringResults(strings, results, string_count);

        delete[] results;
        freeStringArray(strings, string_count);
        break;
    }
}