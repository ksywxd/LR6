#include <gtest/gtest.h>
#include "../include/task3.h"
#include "../include/default.h"

// Тесты для isSymmetric - ИСПРАВЛЕННЫЕ
TEST(IsSymmetricTest, BasicSymmetric) {
    EXPECT_TRUE(isSymmetric("aba", 3));
    EXPECT_TRUE(isSymmetric("abba", 4));
    EXPECT_TRUE(isSymmetric("a", 1));
}

TEST(IsSymmetricTest, BasicNonSymmetric) {
    EXPECT_FALSE(isSymmetric("abc", 3));
    EXPECT_FALSE(isSymmetric("ab", 2));
    EXPECT_FALSE(isSymmetric("abcd", 4));
}

TEST(IsSymmetricTest, WithSpaces) {
    EXPECT_TRUE(isSymmetric("a b a", 5));
    EXPECT_TRUE(isSymmetric("ab  ba", 6));
    EXPECT_TRUE(isSymmetric(" a ", 3));
    EXPECT_FALSE(isSymmetric("a b c", 5));
}

TEST(IsSymmetricTest, EdgeCases) {
    EXPECT_FALSE(isSymmetric("", 0));
    EXPECT_FALSE(isSymmetric(nullptr, 5));
    EXPECT_TRUE(isSymmetric("   ", 3));
}

// ИСПРАВЛЕННЫЙ тест BoundaryValues
TEST(IsSymmetricTest, BoundaryValues) {
    // Длинная симметричная строка (все 'a')
    char long_symmetric[53];
    for (int i = 0; i < 52; i++) {
        long_symmetric[i] = 'a';
    }
    long_symmetric[52] = '\0';
    EXPECT_TRUE(isSymmetric(long_symmetric, 52));

    // Длинная несимметричная строка
    const char* long_nonsymmetric = "abcdefghijklmnopqrstuvwxyz";
    EXPECT_FALSE(isSymmetric(long_nonsymmetric, 26));

    // Строка с максимальной длиной (граница) - упрощенная версия
    char max_length[100];
    for (int i = 0; i < 99; i++) {
        max_length[i] = 'a';
    }
    max_length[99] = '\0';
    EXPECT_TRUE(isSymmetric(max_length, 99));
}

TEST(IsSymmetricTest, RussianLetters) {
    char rus_symmetric1[] = {
        static_cast<char>(0xE0), // а
        static_cast<char>(0xE1), // б
        static_cast<char>(0xE0), // а
        '\0'
    };
    EXPECT_TRUE(isSymmetric(rus_symmetric1, 3));

    char rus_symmetric2[] = {
        static_cast<char>(0xC0), // А
        ' ',
        static_cast<char>(0xC0), // А
        '\0'
    };
    EXPECT_TRUE(isSymmetric(rus_symmetric2, 3));

    char rus_nonsymmetric[] = {
        static_cast<char>(0xE0), // а
        static_cast<char>(0xE1), // б
        static_cast<char>(0xE2), // в
        '\0'
    };
    EXPECT_FALSE(isSymmetric(rus_nonsymmetric, 3));
}

// Тесты для validInput3 (остаются без изменений, так как проходят)
TEST(ValidInput3Test, ValidRussianText) {
    char valid1[] = {
        static_cast<char>(0xE0), // а
        ' ',
        static_cast<char>(0xE1), // б
        '\0'
    };
    EXPECT_TRUE(validInput3(valid1, 3));

    char valid2[] = {
        static_cast<char>(0xC0), // А
        static_cast<char>(0xC1), // Б
        static_cast<char>(0xC2), // В
        '\0'
    };
    EXPECT_TRUE(validInput3(valid2, 3));
}

TEST(ValidInput3Test, ValidWithSpaces) {
    EXPECT_TRUE(validInput3("   ", 3));

    char valid[] = {
        static_cast<char>(0xE0), ' ',
        static_cast<char>(0xE1), ' ',
        static_cast<char>(0xE2),
        '\0'
    };
    EXPECT_TRUE(validInput3(valid, 5));
}

TEST(ValidInput3Test, InvalidCharacters) {
    EXPECT_FALSE(validInput3("abc", 3));
    EXPECT_FALSE(validInput3("123", 3));
    EXPECT_FALSE(validInput3("a.b", 3));

    char invalid[] = {
        static_cast<char>(0xE0), // а
        '1', // цифра - недопустимо
        static_cast<char>(0xE1), // б
        '\0'
    };
    EXPECT_FALSE(validInput3(invalid, 3));
}

TEST(ValidInput3Test, EdgeCases) {
    EXPECT_FALSE(validInput3("", 0));
    EXPECT_FALSE(validInput3(nullptr, 5));
    EXPECT_TRUE(validInput3(" ", 1));

    char one_letter[] = {static_cast<char>(0xE0), '\0'};
    EXPECT_TRUE(validInput3(one_letter, 1));
}

TEST(ValidInput3Test, BoundaryValues) {
    char boundaries[] = {
        static_cast<char>(0xC0), // А
        static_cast<char>(0xDF), // Я
        static_cast<char>(0xE0), // а
        static_cast<char>(0xFF), // я
        static_cast<char>(0xA8), // Ё
        static_cast<char>(0xB8), // ё
        ' ', // пробел
        '\0'
    };
    EXPECT_TRUE(validInput3(boundaries, 7));

    char around_boundaries[] = {
        static_cast<char>(0xBF), // перед А
        static_cast<char>(0xC0), // А
        ' ',
        '\0'
    };
    EXPECT_FALSE(validInput3(around_boundaries, 3));
}

// Тесты для processStrings (остаются без изменений, так как проходят)
TEST(ProcessStringsTest, BasicFunctionality) {
    const int count = 3;
    char** strings = new char*[count];

    strings[0] = new char[4];
    strings[0][0] = 'a'; strings[0][1] = 'b'; strings[0][2] = 'a'; strings[0][3] = '\0';

    strings[1] = new char[4];
    strings[1][0] = 'a'; strings[1][1] = 'b'; strings[1][2] = 'c'; strings[1][3] = '\0';

    strings[2] = new char[6];
    strings[2][0] = 'a'; strings[2][1] = ' '; strings[2][2] = 'b';
    strings[2][3] = ' '; strings[2][4] = 'a'; strings[2][5] = '\0';

    int* results = new int[count];
    processStrings(strings, count, results);

    EXPECT_EQ(results[0], 1);
    EXPECT_EQ(results[1], 0);
    EXPECT_EQ(results[2], 1);

    delete[] results;
    for (int i = 0; i < count; i++) {
        delete[] strings[i];
    }
    delete[] strings;
}

TEST(ProcessStringsTest, RussianStrings) {
    const int count = 2;
    char** strings = new char*[count];

    strings[0] = new char[4];
    strings[0][0] = static_cast<char>(0xE0); // а
    strings[0][1] = static_cast<char>(0xE1); // б
    strings[0][2] = static_cast<char>(0xE0); // а
    strings[0][3] = '\0';

    strings[1] = new char[4];
    strings[1][0] = static_cast<char>(0xE0); // а
    strings[1][1] = static_cast<char>(0xE1); // б
    strings[1][2] = static_cast<char>(0xE2); // в
    strings[1][3] = '\0';

    int* results = new int[count];
    processStrings(strings, count, results);

    EXPECT_EQ(results[0], 1);
    EXPECT_EQ(results[1], 0);

    delete[] results;
    for (int i = 0; i < count; i++) {
        delete[] strings[i];
    }
    delete[] strings;
}

TEST(ProcessStringsTest, EdgeCases) {
    int* results1 = new int[1];
    processStrings(nullptr, 1, results1);
    delete[] results1;

    char* str = new char[4];
    str[0] = 'a'; str[1] = 'b'; str[2] = 'a'; str[3] = '\0';
    char** strings = new char*[1];
    strings[0] = str;

    processStrings(strings, 1, nullptr);

    delete[] strings[0];
    delete[] strings;

    char** empty_strings = new char*[1];
    empty_strings[0] = new char[4];
    empty_strings[0][0] = 't'; empty_strings[0][1] = 'e';
    empty_strings[0][2] = 's'; empty_strings[0][3] = 't';

    int* results2 = new int[1];
    processStrings(empty_strings, 0, results2);

    delete[] results2;
    delete[] empty_strings[0];
    delete[] empty_strings;
}

TEST(ProcessStringsTest, BoundaryValues) {
    const int count = 4;
    char** strings = new char*[count];

    strings[0] = new char[1];
    strings[0][0] = '\0';

    strings[1] = new char[2];
    strings[1][0] = 'a'; strings[1][1] = '\0';

    strings[2] = new char[4];
    strings[2][0] = ' '; strings[2][1] = ' '; strings[2][2] = ' '; strings[2][3] = '\0';

    strings[3] = nullptr;

    int* results = new int[count];
    processStrings(strings, count, results);

    EXPECT_EQ(results[0], 0);
    EXPECT_EQ(results[1], 1);
    EXPECT_EQ(results[2], 1);
    EXPECT_EQ(results[3], 0);

    delete[] results;
    for (int i = 0; i < count; i++) {
        if (strings[i] != nullptr) {
            delete[] strings[i];
        }
    }
    delete[] strings;
}

TEST(ProcessStringsTest, MixedStrings) {
    const int count = 5;
    char** strings = new char*[count];

    strings[0] = new char[4];
    strings[0][0] = 'a'; strings[0][1] = 'b'; strings[0][2] = 'a'; strings[0][3] = '\0';

    strings[1] = new char[3];
    strings[1][0] = 'a'; strings[1][1] = 'a'; strings[1][2] = '\0';

    strings[2] = new char[2];
    strings[2][0] = 'a'; strings[2][1] = '\0';

    strings[3] = new char[4];
    strings[3][0] = 'a'; strings[3][1] = 'b'; strings[3][2] = 'c'; strings[3][3] = '\0';

    strings[4] = new char[6];
    strings[4][0] = 'a'; strings[4][1] = ' '; strings[4][2] = 'b';
    strings[4][3] = ' '; strings[4][4] = 'a'; strings[4][5] = '\0';

    int* results = new int[count];
    processStrings(strings, count, results);

    EXPECT_EQ(results[0], 1);
    EXPECT_EQ(results[1], 1);
    EXPECT_EQ(results[2], 1);
    EXPECT_EQ(results[3], 0);
    EXPECT_EQ(results[4], 1);

    delete[] results;
    for (int i = 0; i < count; i++) {
        delete[] strings[i];
    }
    delete[] strings;
}

// Тесты для freeStringArray
TEST(FreeStringArrayTest, BasicFree) {
    const int size = 3;
    char** arr = new char*[size];
    for (int i = 0; i < size; i++) {
        arr[i] = new char[10];
        arr[i][0] = 't'; arr[i][1] = 'e'; arr[i][2] = 's'; arr[i][3] = 't'; arr[i][4] = '\0';
    }

    freeStringArray(arr, size);
}

TEST(FreeStringArrayTest, EdgeCases) {
    // Граничный случай: nullptr
    freeStringArray(nullptr, 5);

    char** empty_arr = new char*[1];
    empty_arr[0] = nullptr;
    freeStringArray(empty_arr, 0);

    // Граничный случай: массив с nullptr элементами
    char** arr_with_nulls = new char*[3];
    arr_with_nulls[0] = new char[4];
    arr_with_nulls[0][0] = 'a'; arr_with_nulls[0][1] = 'b'; arr_with_nulls[0][2] = 'c'; arr_with_nulls[0][3] = '\0';
    arr_with_nulls[1] = nullptr;
    arr_with_nulls[2] = new char[2];
    arr_with_nulls[2][0] = 'x'; arr_with_nulls[2][1] = '\0';

    freeStringArray(arr_with_nulls, 3);
}

TEST(FreeStringArrayTest, BoundaryValues) {
    const int large_size = 10;
    char** large_arr = new char*[large_size];
    for (int i = 0; i < large_size; i++) {
        large_arr[i] = new char[20];
        for (int j = 0; j < 19; j++) {
            large_arr[i][j] = 'a' + (i + j) % 26;
        }
        large_arr[i][19] = '\0';
    }

    freeStringArray(large_arr, large_size);

    // Пустые строки
    const int size = 2;
    char** empty_strings = new char*[size];
    empty_strings[0] = new char[1];
    empty_strings[0][0] = '\0';
    empty_strings[1] = new char[1];
    empty_strings[1][0] = '\0';

    freeStringArray(empty_strings, size);
}