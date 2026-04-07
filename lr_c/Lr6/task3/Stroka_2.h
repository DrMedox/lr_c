#ifndef STROKA_H
#define STROKA_H

#include <iostream>
using namespace std;

// Наши собственные функции из лабораторной №4
int dlina1(const char*);                    // длина строки
char* kopir(char* dest, const char* src);   // копирование
void sravn(const char*, const char*);       // сравнение (для отладки)
int sravn_int(const char*, const char*);
char* konkat(char* dest, const char* src);  // конкатенация

class Stroka_2 {
    char str[80];  // строка фиксированной длины
public:
    Stroka_2();                          // конструктор по умолчанию
    Stroka_2(const char*);                // конструктор из C-строки
    Stroka_2(const Stroka_2&);               // конструктор копирования
    Stroka_2& operator=(const Stroka_2&);    // перегрузка присваивания
    Stroka_2& operator+(const Stroka_2&);    // перегрузка сцепления
    int operator==(const Stroka_2&);       // перегрузка сравнения
    int dlina();                          // определение длины
    void vvod();                           // ввод строки
    void vyvod();                          // вывод строки
};

#endif