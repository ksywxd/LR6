#include <gtest/gtest.h>
#include "task2.h"
#include "default.h"

// Тесты для isValidSim (остаются без изменений, так как проходят)
TEST(IsValidSimTest, ValidPunctuation) {
    EXPECT_TRUE(isValidSim('.'));
    EXPECT_TRUE(isValidSim('!'));
    EXPECT_TRUE(isValidSim('?'));
    EXPECT_TRUE(isValidSim(':'));
    EXPECT_TRUE(isValidSim(';'));
}

TEST(IsValidSimTest, ValidQuotesAndBrackets) {
    EXPECT_TRUE(isValidSim('"'));
    EXPECT_TRUE(isValidSim('\''));
    EXPECT_TRUE(isValidSim('('));
    EXPECT_TRUE(isValidSim(')'));
    EXPECT_TRUE(isValidSim('-'));
    EXPECT_TRUE(isValidSim(','));
}

TEST(IsValidSimTest, InvalidCharacters) {
    EXPECT_FALSE(isValidSim('a'));
    EXPECT_FALSE(isValidSim('1'));
    EXPECT_FALSE(isValidSim(' '));
    EXPECT_FALSE(isValidSim('@'));
    EXPECT_FALSE(isValidSim('$'));
}

TEST(IsValidSimTest, EdgeCases) {
    EXPECT_FALSE(isValidSim('\0'));
    EXPECT_FALSE(isValidSim('*'));
    EXPECT_FALSE(isValidSim('+'));
}

TEST(IsValidSimTest, BoundaryValues) {
    EXPECT_FALSE(isValidSim(' '));
    EXPECT_TRUE(isValidSim('!'));
    EXPECT_TRUE(isValidSim('"'));
    EXPECT_FALSE(isValidSim('#'));

    EXPECT_TRUE(isValidSim(')'));
    EXPECT_TRUE(isValidSim(','));
    EXPECT_TRUE(isValidSim('-'));
    EXPECT_TRUE(isValidSim('.'));
}

// Тесты для isVowel - ИСПРАВЛЕННЫЕ
TEST(IsVowelTest, RussianVowelsUpperCase) {
    EXPECT_TRUE(isVowel(static_cast<char>(0xC0))); // А
    EXPECT_TRUE(isVowel(static_cast<char>(0xC5))); // Е
    EXPECT_TRUE(isVowel(static_cast<char>(0xC8))); // И
    EXPECT_TRUE(isVowel(static_cast<char>(0xCE))); // О
    EXPECT_TRUE(isVowel(static_cast<char>(0xD3))); // У
    EXPECT_TRUE(isVowel(static_cast<char>(0xDB))); // Ы
    EXPECT_TRUE(isVowel(static_cast<char>(0xDD))); // Э
    EXPECT_TRUE(isVowel(static_cast<char>(0xDE))); // Ю
    EXPECT_TRUE(isVowel(static_cast<char>(0xDF))); // Я
    EXPECT_TRUE(isVowel(static_cast<char>(0xA8))); // Ё
}

TEST(IsVowelTest, RussianVowelsLowerCase) {
    EXPECT_TRUE(isVowel(static_cast<char>(0xE0))); // а
    EXPECT_TRUE(isVowel(static_cast<char>(0xE5))); // е
    EXPECT_TRUE(isVowel(static_cast<char>(0xE8))); // и
    EXPECT_TRUE(isVowel(static_cast<char>(0xEE))); // о
    EXPECT_TRUE(isVowel(static_cast<char>(0xF3))); // у
    EXPECT_TRUE(isVowel(static_cast<char>(0xFB))); // ы
    EXPECT_TRUE(isVowel(static_cast<char>(0xFD))); // э
    EXPECT_TRUE(isVowel(static_cast<char>(0xFE))); // ю
    EXPECT_TRUE(isVowel(static_cast<char>(0xFF))); // я
    EXPECT_TRUE(isVowel(static_cast<char>(0xB8))); // ё
}

TEST(IsVowelTest, RussianConsonants) {
    EXPECT_FALSE(isVowel(static_cast<char>(0xC1))); // Б
    EXPECT_FALSE(isVowel(static_cast<char>(0xC2))); // В
    EXPECT_FALSE(isVowel(static_cast<char>(0xC3))); // Г
    EXPECT_FALSE(isVowel(static_cast<char>(0xC4))); // Д
    EXPECT_FALSE(isVowel(static_cast<char>(0xC6))); // Ж
    EXPECT_FALSE(isVowel(static_cast<char>(0xE1))); // б
    EXPECT_FALSE(isVowel(static_cast<char>(0xE2))); // в
    EXPECT_FALSE(isVowel(static_cast<char>(0xE3))); // г
}

TEST(IsVowelTest, EdgeCases) {
    EXPECT_FALSE(isVowel('A'));
    EXPECT_FALSE(isVowel('a'));
    EXPECT_FALSE(isVowel('1'));
}

TEST(IsVowelTest, BoundaryValues) {
    // Границы вокруг гласных в верхнем регистре
    EXPECT_FALSE(isVowel(static_cast<char>(0xBF))); // перед А (не буква)
    EXPECT_TRUE(isVowel(static_cast<char>(0xC0)));  // А
    EXPECT_TRUE(isVowel(static_cast<char>(0xDF)));  // Я

    EXPECT_FALSE(isVowel(static_cast<char>(0xD0))); // Р - согласная

    EXPECT_TRUE(isVowel(static_cast<char>(0xE0)));  // а
    EXPECT_TRUE(isVowel(static_cast<char>(0xFF)));  // я

    EXPECT_TRUE(isVowel(static_cast<char>(0xFF)));  // я - последняя буква
}

TEST(ValidInput2Test, ValidRussianText) {
    char russian_text[] = {static_cast<char>(0xE0), ' ',
                          static_cast<char>(0xC1), '.', '\0'}; // "а Б."
    EXPECT_TRUE(validInput2(russian_text, 4));
}

TEST(ValidInput2Test, ValidMixedInput) {
    char mixed_input[] = {static_cast<char>(0xE0), '1', ' ', '!', '\0'}; // "а1 !"
    EXPECT_TRUE(validInput2(mixed_input, 4));

    char mixed_input2[] = "123 ";
    mixed_input2[4] = static_cast<char>(0xE0); // "123 а"
    mixed_input2[5] = '\0';
    EXPECT_TRUE(validInput2(mixed_input2, 5));
}

TEST(ValidInput2Test, InvalidCharacters) {
    char invalid_chars[] = "abc@";
    EXPECT_FALSE(validInput2(invalid_chars, 4));

    char invalid_chars2[] = "test$";
    EXPECT_FALSE(validInput2(invalid_chars2, 5));
}

TEST(ValidInput2Test, EdgeCases) {
    EXPECT_FALSE(validInput2("", 0));
    EXPECT_FALSE(validInput2(nullptr, 5));
    EXPECT_TRUE(validInput2("   ", 3));
    EXPECT_TRUE(validInput2("!?,.", 4));
}

TEST(ValidInput2Test, BoundaryValues) {
    // Максимально допустимые символы
    char max_valid[] = {static_cast<char>(0xFF), ' ', '9', '!', '\0'}; // "я 9!"
    EXPECT_TRUE(validInput2(max_valid, 4));

    char mixed_valid[] = {
        '1',
        static_cast<char>(0xE0),  // а
        ',',
        static_cast<char>(0xC1),  // Б
        '!',
        static_cast<char>(0xE2),  // в
        '?',
        static_cast<char>(0xE3),  // г
        ':',
        static_cast<char>(0xE4),  // д
        ';',
        ' ',
        '\0'
    };
    EXPECT_TRUE(validInput2(mixed_valid, 11)); // Длина 11 (без учета '\0')

    // Недопустимый символ в середине
    char with_invalid[] = {static_cast<char>(0xE0), ' ', '1', '@', '\0'}; // "а 1@"
    EXPECT_FALSE(validInput2(with_invalid, 4));
}

TEST(ValidInput2Test, ComplexCases) {
    // Только русские буквы
    char only_russian[] = {static_cast<char>(0xC0), static_cast<char>(0xC1),
                          static_cast<char>(0xC2), '\0'}; // "АБВ"
    EXPECT_TRUE(validInput2(only_russian, 3));

    // Только цифры и пробелы
    EXPECT_TRUE(validInput2("123 456", 7));

    // Только знаки препинания и пробелы
    EXPECT_TRUE(validInput2("! , ?", 5));

    // Комбинация всего допустимого
    char everything[] = {static_cast<char>(0xC0), '1', ' ', '!',
                        static_cast<char>(0xE0), ',', '\0'}; // "А1 !а,"
    EXPECT_TRUE(validInput2(everything, 6));
}

TEST(ValidInput2Test, RussianLetterBoundaries) {
    char first_upper[] = {static_cast<char>(0xC0), '\0'};
    EXPECT_TRUE(validInput2(first_upper, 1));

    char last_lower[] = {static_cast<char>(0xFF), '\0'};
    EXPECT_TRUE(validInput2(last_lower, 1));

    char yo_upper[] = {static_cast<char>(0xA8), '\0'};
    EXPECT_TRUE(validInput2(yo_upper, 1));

    char yo_lower[] = {static_cast<char>(0xB8), '\0'};
    EXPECT_TRUE(validInput2(yo_lower, 1));
}

TEST(ValidInput2Test, DifferentSpaces) {
    EXPECT_TRUE(validInput2(" ", 1));

    char with_tab[] = {static_cast<char>(0xE0), '\t', '1', '\0'};
    EXPECT_TRUE(validInput2(with_tab, 3));

    char with_newline[] = {static_cast<char>(0xE0), '\n', '1', '\0'};
    EXPECT_TRUE(validInput2(with_newline, 3));

    char with_return[] = {static_cast<char>(0xE0), '\r', '1', '\0'};
    EXPECT_TRUE(validInput2(with_return, 3));
}