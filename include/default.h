#ifndef LR6_DEFAULT_H
#define LR6_DEFAULT_H

bool isSpace(int c);
bool isNum(int c);
void clearInputBuffer();
int stringLength(const char* str);
void UserInput(char* user_input, int SIZE, int& length);
void checkInputChoice(int& choice);
bool isRusLetter(char c);

#endif //LR6_DEFAULT_H