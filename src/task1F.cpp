#include <iostream>
#include "default.h"
#include "task1.h"

bool validInput1(const char* user_input, int length) {
    if (user_input == nullptr || length <= 0) return false;

    bool hasNumber = false;

    for (int i = 0; i < length; i++) {
        if (!isNum(user_input[i]) && !isSpace(user_input[i])) {
            return false;
        }
        if (isNum(user_input[i])) {
            hasNumber = true;
        }
    }

    return hasNumber;
}

int numCountFunc(const char* user_input, int length) {
    if (user_input == nullptr || length <= 0) return 0;

    int count = 0;
    bool inNum = false;

    for (int i = 0; i < length; i++) {
        if (isNum(user_input[i])) {
            if (!inNum) {
                count++;
                inNum = true;
            }
        } else {
            inNum = false;
        }
    }

    return count;
}

int* fillArr(const char* user_input, int length, int count) {
    if (user_input == nullptr || length <= 0 || count <= 0) return nullptr;

    int* arr = new int[count]();
    int num = 0;
    int index = 0;
    bool inNum = false;

    for (int i = 0; i < length; i++) {
        if (isNum(user_input[i])) {
            num = num * 10 + (user_input[i] - '0');
            inNum = true;
        } else {
            if (inNum) {
                if (index < count) {
                    arr[index++] = num;
                }
                num = 0;
                inNum = false;
            }
        }
    }

    if (inNum && index < count) {
        arr[index] = num;
    }

    return arr;
}

void printArr(const int* arr, int count) {
    if (arr == nullptr || count <= 0) return;

    for (int i = 0; i < count; i++) {
        std::cout << arr[i] << " ";
    }
    std::cout << std::endl;
}

void swapF(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}

void shakerSort(int* arr, int n) {
    if (arr == nullptr || n <= 1) return;

    int left = 0;
    int right = n - 1;
    bool swapped = true;

    while (swapped && left < right) {
        swapped = false;

        for (int i = left; i < right; i++) {
            if (arr[i] > arr[i + 1]) {
                swapF(arr[i], arr[i + 1]);
                swapped = true;
            }
        }

        if (!swapped) break;
        right--;

        for (int i = right; i > left; i--) {
            if (arr[i] < arr[i - 1]) {
                swapF(arr[i], arr[i - 1]);
                swapped = true;
            }
        }
        left++;
    }
}

void task1() {
    std::cout << "Task 1: Sort numbers in ascending order." << std::endl;
    std::cout << "Only numbers and space allowed." << std::endl;
    const int SIZE = 81;

    while (true) {
        std::cout << "Enter numbers separated by spaces: ";

        char* user_input = new char[SIZE];
        int length = 0;
        UserInput(user_input, SIZE, length);

        if (length == 0) {
            std::cout << "Empty input." << std::endl;
            delete[] user_input;
            continue;
        }

        if (!validInput1(user_input, length)) {
            std::cout << "Invalid input. Only numbers and spaces allowed." << std::endl;
            delete[] user_input;
            continue;
        }

        int count = numCountFunc(user_input, length);
        if (count <= 0) {
            std::cout << "No numbers found." << std::endl;
            delete[] user_input;
            continue;
        }

        int* arr = fillArr(user_input, length, count);

        if (arr == nullptr) {
            std::cout << "Error creating array." << std::endl;
            delete[] user_input;
            continue;
        }

        std::cout << "Original numbers: ";
        printArr(arr, count);

        shakerSort(arr, count);

        std::cout << "Sorted numbers: ";
        printArr(arr, count);

        delete[] arr;
        delete[] user_input;
        break;
    }
}