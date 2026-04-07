// Подключение заголовочных файлов
#include <iostream>      // Для ввода/вывода (cout, endl)
#include <string.h>      // для работы со строками в стиле C (strlen, strcpy, strcat, strcmp)
#include <locale>        // Для локализации
#include <clocale>       // Для C-локализации
#include <windows.h>     // Для Windows-специфичных функций (SetConsoleOutputCP)
using namespace std;     // Использование стандартного пространства имен

/**
 * Главная функция программы
 * Демонстрирует работу основных функций библиотеки string.h
 * для работы со строками в стиле C (нуль-терминированные строки)
 */
int main()
{
    // Настройка кодировки консоли для поддержки русского языка
    SetConsoleOutputCP(CP_UTF8);  // Установка UTF-8 для вывода
    SetConsoleCP(CP_UTF8);        // Установка UTF-8 для ввода
    setlocale(LC_ALL, "ru_RU.UTF-8");  // Установка русской локали
    
    cout << "ИСПОЛЬЗОВАНИЕ ФУНКЦИЙ ИЗ string.h\n\n";
    
    // ==================== ИНИЦИАЛИЗАЦИЯ СТРОК ====================
    // Строки в стиле C - это массивы символов, заканчивающиеся нуль-символом '\0'
    // При инициализации строковым литералом нуль-символ добавляется автоматически
    
    // Создание символьных массивов с запасом (100 элементов)
    char str1[100] = "Hello";        // Строка "Hello" (5 символов + '\0')
    char str2[100] = "World";        // Строка "World"
    char str3[100] = "Hello";        // Такая же как str1, для демонстрации сравнения
    char str4[100] = "C++ Programming";  // Более длинная строка
    
    // Вывод исходных строк
    cout << "Исходные строки:\n";
    cout << "  str1 = \"" << str1 << "\"\n";
    cout << "  str2 = \"" << str2 << "\"\n";
    cout << "  str3 = \"" << str3 << "\"\n";
    cout << "  str4 = \"" << str4 << "\"\n\n";
    
    // ==================== 1. strlen() - ДЛИНА СТРОКИ ====================
    /**
     * size_t strlen(const char *str)
     * Возвращает количество символов в строке до первого нуль-символа '\0'
     * Нуль-символ не учитывается в длине
     */
    cout << "1. ФУНКЦИЯ strlen() - определение длины строки:\n";
    cout << "   Длина str1: " << strlen(str1) << " символов\n";  // 5
    cout << "   Длина str2: " << strlen(str2) << " символов\n";  // 5
    cout << "   Длина str3: " << strlen(str3) << " символов\n";  // 5
    cout << "   Длина str4: " << strlen(str4) << " символов\n\n";  // 15 (C++ Programming)
    
    // ==================== 2. strcpy() - КОПИРОВАНИЕ СТРОК ====================
    /**
     * char* strcpy(char *destination, const char *source)
     * Копирует строку source в destination, включая нуль-символ
     * Важно: destination должен иметь достаточно места для хранения строки
     */
    cout << "2. ФУНКЦИЯ strcpy() - копирование строк:\n";
    
    char buffer[100];                  // Создаем буфер для копирования
    strcpy(buffer, str4);              // Копируем str4 в buffer
    cout << "   strcpy(buffer, str4): buffer = \"" << buffer << "\"\n";
    
    char buffer2[100];
    strcpy(buffer2, "Новая строка");   // Копируем строковый литерал в buffer2
    cout << "   strcpy(buffer2, \"Новая строка\"): buffer2 = \"" << buffer2 << "\"\n\n";
    
    // ==================== 3. strcat() - КОНКАТЕНАЦИЯ СТРОК ====================
    /**
     * char* strcat(char *destination, const char *source)
     * Добавляет (присоединяет) строку source в конец строки destination
     * Нуль-символ destination заменяется первым символом source
     * Важно: destination должен иметь достаточно места для результирующей строки
     */
    cout << "3. ФУНКЦИЯ strcat() - конкатенация (сцепление) строк:\n";
    
    char concat[200] = "Hello";        // Создаем строку с запасом
    strcat(concat, " ");                // Добавляем пробел
    strcat(concat, "World");            // Добавляем "World"
    strcat(concat, "!");                // Добавляем восклицательный знак
    cout << "   Результат конкатенации: \"" << concat << "\"\n";  // "Hello World!"
    
    char concat2[200] = "C++ ";
    strcat(concat2, "is ");
    strcat(concat2, "awesome");
    cout << "   Еще пример: \"" << concat2 << "\"\n\n";  // "C++ is awesome"
    
    // ==================== 4. strcmp() - СРАВНЕНИЕ СТРОК ====================
    /**
     * int strcmp(const char *str1, const char *str2)
     * Сравнивает строки лексикографически (по алфавиту)
     * Возвращает:
     *   < 0 — если str1 меньше str2 (раньше в алфавитном порядке)
     *   = 0 — если строки идентичны
     *   > 0 — если str1 больше str2 (позже в алфавитном порядке)
     * 
     * Сравнение основано на кодах символов (обычно ASCII)
     * Заглавные буквы имеют меньшие коды, чем строчные
     */
    cout << "4. ФУНКЦИЯ strcmp() - сравнение строк:\n";
    
    // Сравнение str1 ("Hello") и str2 ("World")
    int cmp1 = strcmp(str1, str2);
    cout << "   strcmp(str1, str2) = " << cmp1 << " -> ";
    if(cmp1 < 0) cout << "str1 меньше str2\n";      // 'H' (72) < 'W' (87)
    else if(cmp1 > 0) cout << "str1 больше str2\n";
    else cout << "str1 равна str2\n";
    
    // Сравнение одинаковых строк str1 и str3 (обе "Hello")
    int cmp2 = strcmp(str1, str3);
    cout << "   strcmp(str1, str3) = " << cmp2 << " -> ";
    if(cmp2 < 0) cout << "str1 меньше str3\n";
    else if(cmp2 > 0) cout << "str1 больше str3\n";
    else cout << "str1 равна str3 (одинаковые строки)\n";
    
    // Сравнение str4 ("C++ Programming") и str1 ("Hello")
    int cmp3 = strcmp(str4, str1);
    cout << "   strcmp(str4, str1) = " << cmp3 << " -> ";
    if(cmp3 < 0) cout << "str4 меньше str1\n";      // 'C' (67) < 'H' (72)
    else if(cmp3 > 0) cout << "str4 больше str1\n";
    else cout << "str4 равна str1\n";
    
    cout << endl;
    
    // ==================== КОМПЛЕКСНЫЙ ПРИМЕР ====================
    // Демонстрация совместного использования всех функций
    cout << "===== ПРИМЕР СОВМЕСТНОГО ИСПОЛЬЗОВАНИЯ =====\n";
    
    char name[100] = "Иван";           // Строка с именем
    char greeting[200] = "Здравствуйте, ";  // Базовая фраза для приветствия
    
    // strlen - проверяем длину имени
    cout << "Длина имени: " << strlen(name) << " символов\n";
    
    // strcat - создаем полное приветствие
    strcat(greeting, name);             // Добавляем имя: "Здравствуйте, Иван"
    strcat(greeting, "!");               // Добавляем восклицательный знак
    cout << "Приветствие: " << greeting << endl;
    
    // strcpy - создаем резервную копию приветствия
    char backup[200];
    strcpy(backup, greeting);            // Копируем в backup
    cout << "Копия приветствия: " << backup << endl;
    
    // strcmp - проверяем успешность копирования
    if(strcmp(greeting, backup) == 0)    // Сравниваем оригинал и копию
        cout << "Копирование прошло успешно (строки одинаковые)\n";
    else
        cout << "Ошибка копирования\n";
    
    return 0;  // Успешное завершение программы
}