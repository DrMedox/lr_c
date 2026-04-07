#include <iostream>
#include <string.h>
#include <stdlib.h>
#include <locale>
#include <clocale>
#include <windows.h>
using namespace std;

// ==================== ПРОТОТИПЫ ФУНКЦИЙ ====================
// В этом задании все функции используют const char* для входных параметров
// const означает, что функция гарантирует, что не изменит переданные строки

int dlina1(const char*);                    // Длина через цикл for
int dlina2(const char*);                    // Длина через указатели
int dlina3(const char*);                    // Длина через strlen
char* kopir(const char*, const char*);      // Копирование строки (создает новую)
void sravn(const char*, const char*);        // Сравнение строк
char* konkat(const char*, const char*);      // Конкатенация строк (создает новую)

// ==================== НОВЫЕ ФУНКЦИИ ====================
// Функции для работы с массивом строк (двумерный динамический массив)

void printStringArray(char** arr, int count);           // Вывод массива строк
void freeStringArray(char** arr, int count);            // Освобождение памяти
int findLongestString(char** arr, int count);           // Поиск самой длинной строки
int findShortestString(char** arr, int count);          // Поиск самой короткой строки
void sortStringsByLength(char** arr, int count);        // Сортировка по длине
void findDuplicateStrings(char** arr, int count);       // Поиск дубликатов
char* concatenateAllStrings(char** arr, int count);     // Объединение всех строк
void copyStringArray(char** src, char** dest, int count); // Копирование массива
void compareAllStrings(char** arr, int count);           // Сравнение всех строк

/**
 * Главная функция программы
 * Демонстрирует работу с массивом строк и применение всех разработанных функций
 */
int main()
{
    // Настройка кодировки консоли
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    setlocale(LC_ALL, "ru_RU.UTF-8");

    cout << "МАССИВ СТРОК И ПРИМЕНЕНИЕ ФУНКЦИЙ\n\n";
    
    // ==================== 1. СОЗДАНИЕ МАССИВА СТРОК ====================
    // Массив строк в C++ реализуется как массив указателей на char
    // Каждый элемент - это указатель на отдельную строку в динамической памяти
    
    const int NUM_STRINGS = 7;  // Количество строк в массиве
    
    // Выделяем память под массив указателей на строки
    // calloc выделяет память для NUM_STRINGS указателей и обнуляет ее
    char** strings = (char**)calloc(NUM_STRINGS, sizeof(char*));
    if(!strings)
    {
        cout << "Ошибка выделения памяти для массива строк!" << endl;
        return 1;
    }
    
    // Исходные строки для заполнения (константные строковые литералы)
    const char* initialStrings[] = {
        "Hello",
        "World",
        "C++ Programming",
        "Array",
        "of",
        "Strings",
        "Laboratory Work #5"
    };
    
    // Выделяем память для каждой строки и копируем значения
    cout << "1. СОЗДАНИЕ МАССИВА СТРОК:\n";
    for(int i = 0; i < NUM_STRINGS; i++)
    {
        // Определяем необходимый размер (длина строки + 1 для '\0')
        int len = strlen(initialStrings[i]) + 1;
        
        // Выделяем память для конкретной строки
        strings[i] = (char*)calloc(len, sizeof(char));
        
        if(strings[i])
        {
            // Копируем строковый литерал в выделенную память
            strcpy(strings[i], initialStrings[i]);
        }
        else
        {
            cout << "Ошибка выделения памяти для строки " << i << endl;
            // При ошибке освобождаем уже выделенную память
            for(int j = 0; j < i; j++)
                free(strings[j]);
            free(strings);
            return 1;
        }
    }
    
    // Выводим массив строк
    cout << "Создан массив из " << NUM_STRINGS << " строк:\n";
    printStringArray(strings, NUM_STRINGS);
    cout << endl;
    
    // ==================== 2. ПРИМЕНЕНИЕ ФУНКЦИЙ ОПРЕДЕЛЕНИЯ ДЛИНЫ ====================
    cout << "2. ОПРЕДЕЛЕНИЕ ДЛИНЫ КАЖДОЙ СТРОКИ:\n";
    cout << "--------------------------------------------------------\n";
    cout << "Строка                          | dlina1 | dlina2 | dlina3\n";
    cout << "--------------------------------------------------------\n";
    
    // Демонстрация всех трех способов для каждой строки
    for(int i = 0; i < NUM_STRINGS; i++)
    {
        printf("%-30s | %6d | %6d | %6d\n", 
               strings[i], 
               dlina1(strings[i]),   // Наша реализация через for
               dlina2(strings[i]),   // Наша реализация через указатели
               dlina3(strings[i]));  // Стандартная strlen
    }
    cout << endl;
    
    // ==================== 3. ПОИСК ЭКСТРЕМУМОВ ====================
    cout << "3. ПОИСК СТРОК:\n";
    int longest = findLongestString(strings, NUM_STRINGS);
    int shortest = findShortestString(strings, NUM_STRINGS);
    
    cout << "   Самая длинная строка [" << longest << "]: \"" 
         << strings[longest] << "\" (длина " << dlina1(strings[longest]) << ")\n";
    cout << "   Самая короткая строка [" << shortest << "]: \"" 
         << strings[shortest] << "\" (длина " << dlina1(strings[shortest]) << ")\n";
    cout << endl;
    
    // ==================== 4. КОПИРОВАНИЕ МАССИВА ====================
    cout << "4. КОПИРОВАНИЕ МАССИВА СТРОК:\n";
    
    // Создаем копию массива
    char** strings_copy = (char**)calloc(NUM_STRINGS, sizeof(char*));
    if(strings_copy)
    {
        copyStringArray(strings, strings_copy, NUM_STRINGS);
        cout << "   Оригинал:     ";
        printStringArray(strings, NUM_STRINGS);
        cout << "   Копия:        ";
        printStringArray(strings_copy, NUM_STRINGS);
        
        // Демонстрируем, что копии независимы - изменяем одну строку
        char* modified = konkat(strings_copy[0], " (COPY)");
        if(modified)
        {
            free(strings_copy[0]);        // Освобождаем старую строку
            strings_copy[0] = modified;    // Заменяем на модифицированную
            cout << "   Копия после изменения: ";
            printStringArray(strings_copy, NUM_STRINGS);
        }
        
        // Освобождаем память копии
        freeStringArray(strings_copy, NUM_STRINGS);
    }
    cout << endl;
    
    // ==================== 5. СРАВНЕНИЕ СТРОК ====================
    cout << "5. СРАВНЕНИЕ ВСЕХ СТРОК МЕЖДУ СОБОЙ:\n";
    compareAllStrings(strings, NUM_STRINGS);
    cout << endl;
    
    // ==================== 6. КОНКАТЕНАЦИЯ ВСЕХ СТРОК ====================
    cout << "6. КОНКАТЕНАЦИЯ ВСЕХ СТРОК:\n";
    char* allStrings = concatenateAllStrings(strings, NUM_STRINGS);
    if(allStrings)
    {
        cout << "   Результат: \"" << allStrings << "\"\n";
        cout << "   Длина результата: " << dlina1(allStrings) << " символов\n";
        free(allStrings);  // Освобождаем память
    }
    cout << endl;
    
    // ==================== 7. ПОИСК ДУБЛИКАТОВ ====================
    cout << "7. ПОИСК ОДИНАКОВЫХ СТРОК:\n";
    
    // Создаем массив с дубликатом для демонстрации
    char** strings_with_duplicate = (char**)calloc(NUM_STRINGS + 1, sizeof(char*));
    copyStringArray(strings, strings_with_duplicate, NUM_STRINGS);
    
    // Добавляем копию первой строки (создаем дубликат)
    strings_with_duplicate[NUM_STRINGS] = kopir(strings[0], strings[0]);
    
    cout << "   Массив с дубликатом:\n";
    printStringArray(strings_with_duplicate, NUM_STRINGS + 1);
    
    // Ищем дубликаты
    findDuplicateStrings(strings_with_duplicate, NUM_STRINGS + 1);
    
    freeStringArray(strings_with_duplicate, NUM_STRINGS + 1);
    cout << endl;
    
    // ==================== 8. СОРТИРОВКА ПО ДЛИНЕ ====================
    cout << "8. СОРТИРОВКА СТРОК ПО ДЛИНЕ:\n";
    cout << "   До сортировки: ";
    printStringArray(strings, NUM_STRINGS);
    
    // Создаем копию для сортировки (чтобы не портить оригинал)
    char** strings_to_sort = (char**)calloc(NUM_STRINGS, sizeof(char*));
    copyStringArray(strings, strings_to_sort, NUM_STRINGS);
    
    // Сортируем по возрастанию длины
    sortStringsByLength(strings_to_sort, NUM_STRINGS);
    
    cout << "   После сортировки (по возрастанию длины): ";
    printStringArray(strings_to_sort, NUM_STRINGS);
    
    freeStringArray(strings_to_sort, NUM_STRINGS);
    cout << endl;
    
    // ==================== 9. ДЕМОНСТРАЦИЯ УКАЗАТЕЛЕЙ ====================
    cout << "9. ДЕМОНСТРАЦИЯ РАБОТЫ С УКАЗАТЕЛЯМИ:\n";
    cout << "   Адреса строк в памяти:\n";
    for(int i = 0; i < NUM_STRINGS; i++)
    {
        // Выводим адрес каждой строки (где она хранится в куче)
        printf("   strings[%d] = %p -> \"%s\"\n", i, (void*)strings[i], strings[i]);
    }
    cout << endl;
    
    // ==================== 10. КОПИРОВАНИЕ КАЖДОЙ СТРОКИ ====================
    cout << "10. СОЗДАНИЕ КОПИЙ КАЖДОЙ СТРОКИ:\n";
    char** string_copies = (char**)calloc(NUM_STRINGS, sizeof(char*));
    
    // Создаем независимые копии каждой строки
    for(int i = 0; i < NUM_STRINGS; i++)
    {
        string_copies[i] = kopir(strings[i], strings[i]);
    }
    
    cout << "   Оригиналы:  ";
    printStringArray(strings, NUM_STRINGS);
    cout << "   Копии:      ";
    printStringArray(string_copies, NUM_STRINGS);
    
    freeStringArray(string_copies, NUM_STRINGS);
    cout << endl;
    
    // ==================== ОСВОБОЖДЕНИЕ ПАМЯТИ ====================
    freeStringArray(strings, NUM_STRINGS);
    
    return 0;
}

// ==================== РЕАЛИЗАЦИЯ ФУНКЦИЙ ====================

/**
 * Вывод массива строк на экран
 * @param arr - массив указателей на строки
 * @param count - количество строк в массиве
 */
void printStringArray(char** arr, int count)
{
    cout << "[";
    for(int i = 0; i < count; i++)
    {
        if(arr[i])
            cout << "\"" << arr[i] << "\"";
        else
            cout << "NULL";
        
        if(i < count - 1)
            cout << ", ";
    }
    cout << "]\n";
}

/**
 * Освобождение памяти, занятой массивом строк
 * @param arr - массив указателей на строки
 * @param count - количество строк
 * 
 * Сначала освобождаем каждую строку, затем сам массив указателей
 */
void freeStringArray(char** arr, int count)
{
    if(!arr) return;
    
    for(int i = 0; i < count; i++)
    {
        if(arr[i])
            free(arr[i]);  // Освобождаем каждую строку
    }
    free(arr);  // Освобождаем массив указателей
}

/**
 * Поиск индекса самой длинной строки
 * @param arr - массив строк
 * @param count - количество строк
 * @return индекс самой длинной строки или -1 при ошибке
 */
int findLongestString(char** arr, int count)
{
    if(!arr || count == 0) return -1;
    
    int maxLen = dlina1(arr[0]);  // Длина первой строки
    int maxIndex = 0;
    
    for(int i = 1; i < count; i++)
    {
        int len = dlina1(arr[i]);
        if(len > maxLen)
        {
            maxLen = len;
            maxIndex = i;
        }
    }
    
    return maxIndex;
}

/**
 * Поиск индекса самой короткой строки
 * @param arr - массив строк
 * @param count - количество строк
 * @return индекс самой короткой строки или -1 при ошибке
 */
int findShortestString(char** arr, int count)
{
    if(!arr || count == 0) return -1;
    
    int minLen = dlina1(arr[0]);  // Длина первой строки
    int minIndex = 0;
    
    for(int i = 1; i < count; i++)
    {
        int len = dlina1(arr[i]);
        if(len < minLen)
        {
            minLen = len;
            minIndex = i;
        }
    }
    
    return minIndex;
}

/**
 * Сортировка строк по длине (метод пузырька)
 * @param arr - массив строк (будет изменен)
 * @param count - количество строк
 * 
 * Сортировка выполняется перестановкой указателей,
 * сами строки не перемещаются в памяти
 */
void sortStringsByLength(char** arr, int count)
{
    if(!arr || count <= 1) return;
    
    // Алгоритм пузырьковой сортировки
    for(int i = 0; i < count - 1; i++)
    {
        for(int j = 0; j < count - i - 1; j++)
        {
            // Сравниваем длины соседних строк
            if(dlina1(arr[j]) > dlina1(arr[j + 1]))
            {
                // Меняем местами указатели (сами строки не копируются)
                char* temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

/**
 * Поиск дубликатов (одинаковых строк) в массиве
 * @param arr - массив строк
 * @param count - количество строк
 */
void findDuplicateStrings(char** arr, int count)
{
    if(!arr || count <= 1) return;
    
    bool found = false;
    
    // Сравниваем каждую строку с каждой
    for(int i = 0; i < count - 1; i++)
    {
        for(int j = i + 1; j < count; j++)
        {
            if(arr[i] && arr[j])
            {
                // Используем встроенную функцию сравнения
                int k = 0;
                while(arr[i][k] != '\0' && arr[j][k] != '\0' && arr[i][k] == arr[j][k])
                    k++;
                
                // Если обе строки закончились одновременно - они равны
                if(arr[i][k] == '\0' && arr[j][k] == '\0')
                {
                    cout << "   Найдены одинаковые строки: [" << i << "] \"" 
                         << arr[i] << "\" и [" << j << "] \"" << arr[j] << "\"\n";
                    found = true;
                }
            }
        }
    }
    
    if(!found)
        cout << "   Одинаковые строки не найдены\n";
}

/**
 * Конкатенация всех строк массива в одну с пробелами
 * @param arr - массив строк
 * @param count - количество строк
 * @return новая строка, содержащая все строки через пробел
 */
char* concatenateAllStrings(char** arr, int count)
{
    if(!arr || count == 0) return NULL;
    
    // Вычисляем общую длину всех строк
    int totalLen = 0;
    for(int i = 0; i < count; i++)
    {
        if(arr[i])
            totalLen += dlina1(arr[i]);
    }
    
    // Добавляем пробелы между строками (count-1 пробелов)
    totalLen += count - 1;  // пробелы между строками
    totalLen += 1;          // завершающий нуль
    
    // Выделяем память под результат
    char* result = (char*)calloc(totalLen, sizeof(char));
    if(!result) return NULL;
    
    // Конкатенируем все строки
    for(int i = 0; i < count; i++)
    {
        if(arr[i])
        {
            // Находим текущий конец результирующей строки
            int len = dlina1(result);
            
            // Добавляем текущую строку
            int j = 0;
            while(arr[i][j] != '\0')
            {
                result[len + j] = arr[i][j];
                j++;
            }
            
            // Добавляем пробел после строки (кроме последней)
            if(i < count - 1)
                result[len + j] = ' ';
        }
    }
    
    return result;
}

/**
 * Копирование всего массива строк
 * @param src - исходный массив
 * @param dest - целевой массив (должен быть выделен)
 * @param count - количество строк
 * 
 * Создает независимые копии всех строк
 */
void copyStringArray(char** src, char** dest, int count)
{
    if(!src || !dest) return;
    
    for(int i = 0; i < count; i++)
    {
        if(src[i])
        {
            // Создаем копию каждой строки
            dest[i] = kopir(src[i], src[i]);
        }
        else
        {
            dest[i] = NULL;
        }
    }
}

/**
 * Сравнение всех пар строк в массиве
 * @param arr - массив строк
 * @param count - количество строк
 */
void compareAllStrings(char** arr, int count)
{
    if(!arr || count == 0) return;
    
    for(int i = 0; i < count; i++)
    {
        for(int j = i + 1; j < count; j++)
        {
            cout << "   Сравнение строк [" << i << "] и [" << j << "]: ";
            sravn(arr[i], arr[j]);
        }
    }
}

// ==================== БАЗОВЫЕ ФУНКЦИИ ====================
// Все функции теперь принимают const char* для гарантии неизменности строк

/**
 * Определение длины строки через цикл for
 * @param str - указатель на строку (константный)
 * @return длина строки
 */
int dlina1(const char* str)
{
    if(!str) return 0;
    int length = 0;
    for(int i = 0; str[i] != '\0'; i++)
        length++;
    return length;
}

/**
 * Определение длины строки через арифметику указателей
 * @param str - указатель на строку (константный)
 * @return длина строки
 */
int dlina2(const char* str)
{
    if(!str) return 0;
    const char* ptr = str;  // const char* для совместимости
    while(*ptr != '\0')
        ptr++;
    return ptr - str;
}

/**
 * Определение длины строки через стандартную функцию
 * @param str - указатель на строку (константный)
 * @return длина строки
 */
int dlina3(const char* str)
{
    if(!str) return 0;
    return strlen(str);
}

/**
 * Создание копии строки в динамической памяти
 * @param dest - не используется (для совместимости)
 * @param src - исходная строка
 * @return указатель на новую строку
 * 
 * Параметры const гарантируют, что исходные строки не будут изменены
 */
char* kopir(const char* dest, const char* src)
{
    if(!dest || !src) return NULL;
    
    int len = dlina1(src) + 1;
    char* new_str = (char*)calloc(len, sizeof(char));
    
    if(!new_str)
    {
        cout << "Ошибка выделения памяти при копировании!" << endl;
        return NULL;
    }
    
    int i = 0;
    while(src[i] != '\0')
    {
        new_str[i] = src[i];
        i++;
    }
    
    return new_str;
}

/**
 * Сравнение двух строк
 * @param str1 - первая строка (константная)
 * @param str2 - вторая строка (константная)
 */
void sravn(const char* str1, const char* str2)
{
    if(!str1 || !str2)
    {
        cout << "Одна из строк равна NULL\n";
        return;
    }
    
    int i = 0;
    while(str1[i] != '\0' && str2[i] != '\0' && str1[i] == str2[i])
        i++;
    
    if(str1[i] == '\0' && str2[i] == '\0')
        cout << "Строки равны\n";
    else if(str1[i] < str2[i])
        cout << "Первая строка меньше второй\n";
    else
        cout << "Первая строка больше второй\n";
}

/**
 * Конкатенация двух строк с созданием новой
 * @param str1 - первая строка (константная)
 * @param str2 - вторая строка (константная)
 * @return новая строка = str1 + str2
 */
char* konkat(const char* str1, const char* str2)
{
    if(!str1 || !str2) return NULL;
    
    int len1 = dlina1(str1);
    int len2 = dlina1(str2);
    int total_len = len1 + len2 + 1;
    
    char* new_str = (char*)calloc(total_len, sizeof(char));
    
    if(!new_str)
    {
        cout << "Ошибка выделения памяти при конкатенации!" << endl;
        return NULL;
    }
    
    // Копируем первую строку
    int i = 0;
    while(str1[i] != '\0')
    {
        new_str[i] = str1[i];
        i++;
    }
    
    // Добавляем вторую строку
    int j = 0;
    while(str2[j] != '\0')
    {
        new_str[i + j] = str2[j];
        j++;
    }
    
    return new_str;
}