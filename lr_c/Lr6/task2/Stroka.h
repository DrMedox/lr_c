#ifndef STROKA_H
#define STROKA_H

#include <iostream>
#include <cstring>
using namespace std;

class Stroka {
    char str[80];  // строка фиксированной длины
public:
    Stroka();                          // конструктор по умолчанию
    Stroka(char*);                      // конструктор из C-строки
    Stroka(const Stroka&);               // конструктор копирования
    Stroka& operator=(const Stroka&);    // перегрузка присваивания
    Stroka& operator+(const Stroka&);    // перегрузка сцепления
    int operator==(const Stroka&);       // перегрузка сравнения
    int dlina();                          // определение длины
    void vvod();                           // ввод строки
    void vyvod();                          // вывод строки
};

#endif