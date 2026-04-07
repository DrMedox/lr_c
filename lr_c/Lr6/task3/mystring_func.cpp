// #include "Stroka_2.h"
#include <iostream>
using namespace std;

// Функция определения длины строки (способ 1)
int dlina1(const char* str)
{
    if(!str) return 0;
    int length = 0;
    for(int i = 0; str[i] != '\0'; i++)
        length++;
    return length;
}

// Функция копирования строк (аналог strcpy)
char* kopir(char* dest, const char* src)
{
    if(!dest || !src) return dest;
    
    int i = 0;
    while(src[i] != '\0')
    {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
    
    return dest;
}

// Функция сравнения строк (аналог strcmp)
void sravn(const char* str1, const char* str2)
{
    if(!str1 || !str2)
    {
        cout << "Одна из строк равна NULL" << endl;
        return;
    }
    
    int i = 0;
    while(str1[i] != '\0' && str2[i] != '\0' && str1[i] == str2[i])
        i++;
    
    if(str1[i] == '\0' && str2[i] == '\0')
        cout << "Строки равны" << endl;
    else if(str1[i] < str2[i])
        cout << "Первая строка меньше второй" << endl;
    else
        cout << "Первая строка больше второй" << endl;
}

// Функция сравнения для оператора == (возвращает int)
int sravn_int(const char* str1, const char* str2)
{
    if(!str1 || !str2) return -1;
    
    int i = 0;
    while(str1[i] != '\0' && str2[i] != '\0' && str1[i] == str2[i])
        i++;
    
    if(str1[i] == '\0' && str2[i] == '\0')
        return 0;  // равны
    else if(str1[i] < str2[i])
        return -1; // меньше
    else
        return 1;  // больше
}

// Функция конкатенации строк (аналог strcat)
char* konkat(char* dest, const char* src)
{
    if(!dest || !src) return dest;
    
    // Находим конец первой строки
    int dest_len = dlina1(dest);
    int i = 0;
    
    // Добавляем вторую строку
    while(src[i] != '\0')
    {
        dest[dest_len + i] = src[i];
        i++;
    }
    dest[dest_len + i] = '\0';
    
    return dest;
}