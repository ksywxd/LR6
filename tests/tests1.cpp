#include <gtest/gtest.h>
#include "task1.h"
#include "default.h"

// Тесты для validInput1
TEST(ValidInput1Test, ValidInput) {
    EXPECT_TRUE(validInput1("123 456", 7));
    EXPECT_TRUE(validInput1("1 2 3", 5));
    EXPECT_TRUE(validInput1("0", 1));
}

TEST(ValidInput1Test, InvalidInput) {
    EXPECT_FALSE(validInput1("abc", 3));
    EXPECT_FALSE(validInput1("12a34", 5));
    EXPECT_FALSE(validInput1("1.23", 4));
}

TEST(ValidInput1Test, EdgeCases) {
    // Граничный случай: пустая строка
    EXPECT_FALSE(validInput1("", 0));

    // Граничный случай: nullptr
    EXPECT_FALSE(validInput1(nullptr, 5));
}

TEST(ValidInput1Test, BoundaryValues) {
    // Только пробелы (нет чисел)
    EXPECT_FALSE(validInput1("   ", 3));

    // Пробелы в начале и конце
    EXPECT_TRUE(validInput1(" 123 ", 5));

    // Очень длинное число
    EXPECT_TRUE(validInput1("1234567890", 10));
}

TEST(ValidInput1Test, MixedCases) {
    // Много пробелов между числами
    EXPECT_TRUE(validInput1("1  2   3", 8));

    // Табуляции и переводы строки
    EXPECT_TRUE(validInput1("1\t2\n3", 5));
}

// Тесты для numCountFunc
TEST(NumCountFuncTest, SingleNumbers) {
    EXPECT_EQ(numCountFunc("1", 1), 1);
    EXPECT_EQ(numCountFunc("0", 1), 1);
    EXPECT_EQ(numCountFunc("9", 1), 1);
}

TEST(NumCountFuncTest, MultipleNumbers) {
    EXPECT_EQ(numCountFunc("123 456", 7), 2);
    EXPECT_EQ(numCountFunc("1 2 3", 5), 3);
    EXPECT_EQ(numCountFunc("10 20 30", 8), 3);
}

TEST(NumCountFuncTest, EdgeCases) {
    // Граничный случай: пустая строка
    EXPECT_EQ(numCountFunc("", 0), 0);

    // Граничный случай: nullptr
    EXPECT_EQ(numCountFunc(nullptr, 5), 0);
}

TEST(NumCountFuncTest, BoundaryValues) {
    // Только пробелы
    EXPECT_EQ(numCountFunc("   ", 3), 0);

    // Числа с множественными пробелами
    EXPECT_EQ(numCountFunc("1  2   3", 8), 3);

    // Очень длинное число считается как одно
    EXPECT_EQ(numCountFunc("1234567890", 10), 1);
}

TEST(NumCountFuncTest, ComplexCases) {
    // Числа в начале и конце
    EXPECT_EQ(numCountFunc("1 abc 2", 7), 2);

    // Смешанные разделители
    EXPECT_EQ(numCountFunc("1\t2\n3", 5), 3);
}

// Тесты для fillArr
TEST(FillArrTest, SingleNumber) {
    const char* input = "123";
    int* arr = fillArr(input, 3, 1);
    ASSERT_NE(arr, nullptr);
    EXPECT_EQ(arr[0], 123);
    delete[] arr;
}

TEST(FillArrTest, MultipleNumbers) {
    const char* input = "123 456 789";
    int* arr = fillArr(input, 11, 3);
    ASSERT_NE(arr, nullptr);
    EXPECT_EQ(arr[0], 123);
    EXPECT_EQ(arr[1], 456);
    EXPECT_EQ(arr[2], 789);
    delete[] arr;
}

TEST(FillArrTest, EdgeCases) {
    // Граничный случай: nullptr
    int* arr1 = fillArr(nullptr, 5, 1);
    EXPECT_EQ(arr1, nullptr);

    // Граничный случай: count = 0
    int* arr2 = fillArr("123", 3, 0);
    EXPECT_EQ(arr2, nullptr);
}

TEST(FillArrTest, BoundaryValues) {
    // Пустая строка
    int* arr1 = fillArr("", 0, 0);
    EXPECT_EQ(arr1, nullptr);

    // Числа с пробелами в начале и конце
    const char* input = "  123 456  ";
    int* arr2 = fillArr(input, 11, 2);
    ASSERT_NE(arr2, nullptr);
    EXPECT_EQ(arr2[0], 123);
    EXPECT_EQ(arr2[1], 456);
    delete[] arr2;
}

TEST(FillArrTest, ComplexCases) {
    // Много пробелов между числами
    const char* input = "1  2   3";
    int* arr = fillArr(input, 8, 3);
    ASSERT_NE(arr, nullptr);
    EXPECT_EQ(arr[0], 1);
    EXPECT_EQ(arr[1], 2);
    EXPECT_EQ(arr[2], 3);
    delete[] arr;

    // Числа разной длины
    const char* input2 = "1 23 456";
    int* arr2 = fillArr(input2, 8, 3);
    ASSERT_NE(arr2, nullptr);
    EXPECT_EQ(arr2[0], 1);
    EXPECT_EQ(arr2[1], 23);
    EXPECT_EQ(arr2[2], 456);
    delete[] arr2;
}

// Тесты для shakerSort
TEST(ShakerSortTest, SortedArray) {
    int arr[] = {1, 2, 3, 4, 5};
    shakerSort(arr, 5);
    EXPECT_EQ(arr[0], 1);
    EXPECT_EQ(arr[1], 2);
    EXPECT_EQ(arr[2], 3);
    EXPECT_EQ(arr[3], 4);
    EXPECT_EQ(arr[4], 5);
}

TEST(ShakerSortTest, ReverseSortedArray) {
    int arr[] = {5, 4, 3, 2, 1};
    shakerSort(arr, 5);
    EXPECT_EQ(arr[0], 1);
    EXPECT_EQ(arr[1], 2);
    EXPECT_EQ(arr[2], 3);
    EXPECT_EQ(arr[3], 4);
    EXPECT_EQ(arr[4], 5);
}

TEST(ShakerSortTest, EdgeCases) {
    // Граничный случай: пустой массив
    int* arr1 = nullptr;
    shakerSort(arr1, 0); // Не должно падать

    // Граничный случай: массив из одного элемента
    int arr2[] = {42};
    shakerSort(arr2, 1);
    EXPECT_EQ(arr2[0], 42);
}

TEST(ShakerSortTest, BoundaryValues) {
    // Минимальные и максимальные значения
    int arr[] = {INT_MAX, INT_MIN, 0};
    shakerSort(arr, 3);
    EXPECT_EQ(arr[0], INT_MIN);
    EXPECT_EQ(arr[1], 0);
    EXPECT_EQ(arr[2], INT_MAX);

    // Все одинаковые элементы
    int arr2[] = {5, 5, 5, 5};
    shakerSort(arr2, 4);
    EXPECT_EQ(arr2[0], 5);
    EXPECT_EQ(arr2[1], 5);
    EXPECT_EQ(arr2[2], 5);
    EXPECT_EQ(arr2[3], 5);
}

TEST(ShakerSortTest, ComplexCases) {
    // Случайный порядок
    int arr[] = {3, 1, 4, 1, 5, 9, 2, 6};
    shakerSort(arr, 8);
    EXPECT_EQ(arr[0], 1);
    EXPECT_EQ(arr[1], 1);
    EXPECT_EQ(arr[2], 2);
    EXPECT_EQ(arr[3], 3);
    EXPECT_EQ(arr[4], 4);
    EXPECT_EQ(arr[5], 5);
    EXPECT_EQ(arr[6], 6);
    EXPECT_EQ(arr[7], 9);

    // Отрицательные числа
    int arr2[] = {-5, -1, -3, 0, 2, -2};
    shakerSort(arr2, 6);
    EXPECT_EQ(arr2[0], -5);
    EXPECT_EQ(arr2[1], -3);
    EXPECT_EQ(arr2[2], -2);
    EXPECT_EQ(arr2[3], -1);
    EXPECT_EQ(arr2[4], 0);
    EXPECT_EQ(arr2[5], 2);
}

// Тесты для swapF
TEST(SwapFTest, BasicSwap) {
    int a = 5, b = 10;
    swapF(a, b);
    EXPECT_EQ(a, 10);
    EXPECT_EQ(b, 5);
}

TEST(SwapFTest, SameValues) {
    int a = 7, b = 7;
    swapF(a, b);
    EXPECT_EQ(a, 7);
    EXPECT_EQ(b, 7);
}

TEST(SwapFTest, EdgeCases) {
    // Граничный случай: минимальные значения
    int a = INT_MIN, b = INT_MAX;
    swapF(a, b);
    EXPECT_EQ(a, INT_MAX);
    EXPECT_EQ(b, INT_MIN);

    // Граничный случай: ноль
    int c = 0, d = 100;
    swapF(c, d);
    EXPECT_EQ(c, 100);
    EXPECT_EQ(d, 0);
}

TEST(SwapFTest, BoundaryValues) {
    // Отрицательные числа
    int a = -5, b = -10;
    swapF(a, b);
    EXPECT_EQ(a, -10);
    EXPECT_EQ(b, -5);

    // Большие числа
    int c = 1000000, d = 2000000;
    swapF(c, d);
    EXPECT_EQ(c, 2000000);
    EXPECT_EQ(d, 1000000);
}

TEST(SwapFTest, MultipleSwaps) {
    int a = 1, b = 2, c = 3;
    swapF(a, b);
    swapF(b, c);
    EXPECT_EQ(a, 2);
    EXPECT_EQ(b, 3);
    EXPECT_EQ(c, 1);
}