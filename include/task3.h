#ifndef LR6_TASK3_H
#define LR6_TASK3_H

bool isSymmetric(const char* str, int length);
void processStrings(char** strings, int string_count, int* results);
void printStringResults(char** strings, const int* results, int string_count);
void freeStringArray(char** arr, int size);
bool validInput3(const char* user_input, int length);
void task3();

#endif //LR6_TASK3_H