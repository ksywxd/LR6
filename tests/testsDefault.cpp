#include <gtest/gtest.h>
#include "default.h"

// Тесты для isSpace
TEST(IsSpaceTest, BasicSpaces) {
    EXPECT_TRUE(isSpace(' '));
    EXPECT_TRUE(isSpace('\t'));
    EXPECT_TRUE(isSpace('\n'));
    EXPECT_TRUE(isSpace('\r'));
}

TEST(IsSpaceTest, NonSpaceCharacters) {
    EXPECT_FALSE(isSpace('a'));
    EXPECT_FALSE(isSpace('1'));
    EXPECT_FALSE(isSpace('.'));
    EXPECT_FALSE(isSpace('@'));
}

TEST(IsSpaceTest, EdgeCases) {
    EXPECT_FALSE(isSpace('\0'));
    EXPECT_FALSE(isSpace('\x1B'));
}

TEST(IsSpaceTest, BoundaryValues) {
    EXPECT_FALSE(isSpace('!'));
    EXPECT_TRUE(isSpace(' '));
    EXPECT_FALSE(isSpace('"'));
}

// Тесты для isNum
TEST(IsNumTest, AllDigits) {
    EXPECT_TRUE(isNum('0'));
    EXPECT_TRUE(isNum('1'));
    EXPECT_TRUE(isNum('5'));
    EXPECT_TRUE(isNum('9'));
}

TEST(IsNumTest, NonDigitCharacters) {
    EXPECT_FALSE(isNum('a'));
    EXPECT_FALSE(isNum('Z'));
    EXPECT_FALSE(isNum(' '));
    EXPECT_FALSE(isNum('.'));
}

TEST(IsNumTest, EdgeCases) {
    EXPECT_FALSE(isNum('/'));
    EXPECT_FALSE(isNum(':'));
}

TEST(IsNumTest, BoundaryValues) {
    EXPECT_FALSE(isNum('0' - 1));
    EXPECT_TRUE(isNum('0'));
    EXPECT_TRUE(isNum('9'));
    EXPECT_FALSE(isNum('9' + 1));
}

// Тесты для isRusLetter
TEST(IsRusLetterTest, RussianUpperCase) {
    EXPECT_TRUE(isRusLetter(static_cast<char>(0xC0)));
    EXPECT_TRUE(isRusLetter(static_cast<char>(0xCF)));
    EXPECT_TRUE(isRusLetter(static_cast<char>(0xDF)));
}

TEST(IsRusLetterTest, RussianLowerCase) {
    EXPECT_TRUE(isRusLetter(static_cast<char>(0xE0)));
    EXPECT_TRUE(isRusLetter(static_cast<char>(0xF0)));
    EXPECT_TRUE(isRusLetter(static_cast<char>(0xFF)));
}

TEST(IsRusLetterTest, YoLetters) {
    EXPECT_TRUE(isRusLetter(static_cast<char>(0xA8)));
    EXPECT_TRUE(isRusLetter(static_cast<char>(0xB8)));
}

TEST(IsRusLetterTest, NonRussianCharacters) {
    EXPECT_FALSE(isRusLetter('A'));
    EXPECT_FALSE(isRusLetter('z'));
    EXPECT_FALSE(isRusLetter(' '));
    EXPECT_FALSE(isRusLetter('1'));
}

TEST(IsRusLetterTest, EdgeCases) {
    EXPECT_FALSE(isRusLetter(static_cast<char>(0xBF)));
}

TEST(IsRusLetterTest, BoundaryValues) {
    // Границы диапазона А-Я (0xC0-0xDF)
    EXPECT_FALSE(isRusLetter(static_cast<char>(0xBF))); // перед А
    EXPECT_TRUE(isRusLetter(static_cast<char>(0xC0)));  // А
    EXPECT_TRUE(isRusLetter(static_cast<char>(0xCF)));  // П (середина)
    EXPECT_TRUE(isRusLetter(static_cast<char>(0xDF)));  // Я

    // Границы диапазона а-я (0xE0-0xFF)
    EXPECT_TRUE(isRusLetter(static_cast<char>(0xE0)));  // а
    EXPECT_TRUE(isRusLetter(static_cast<char>(0xF0)));  // р (середина)
    EXPECT_TRUE(isRusLetter(static_cast<char>(0xFF)));  // я

    // Буквы Ё и ё (отдельные коды)
    EXPECT_TRUE(isRusLetter(static_cast<char>(0xA8)));  // Ё
    EXPECT_TRUE(isRusLetter(static_cast<char>(0xB8)));  // ё
}

// Тесты для stringLength
TEST(StringLengthTest, NormalStrings) {
    EXPECT_EQ(stringLength("hello"), 5);
    EXPECT_EQ(stringLength("test"), 4);
    EXPECT_EQ(stringLength("a"), 1);
}

TEST(StringLengthTest, EmptyAndNull) {
    EXPECT_EQ(stringLength(""), 0);
    EXPECT_EQ(stringLength(nullptr), 0);
}

TEST(StringLengthTest, StringsWithSpaces) {
    EXPECT_EQ(stringLength("hello world"), 11);
    EXPECT_EQ(stringLength("  "), 2);
    EXPECT_EQ(stringLength(" a "), 3);
}

TEST(StringLengthTest, EdgeCases) {
    char str_with_null[] = "hello\0world";
    EXPECT_EQ(stringLength(str_with_null), 5);

    const char* long_str = "this is a relatively long string for testing";
    EXPECT_EQ(stringLength(long_str), 44);
}