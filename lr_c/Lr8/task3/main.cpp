#include <iostream>     // Для ввода-вывода (cout, cin, cerr)
#include <fstream>      // Для работы с файлами через потоки (ifstream, ofstream)
#include <string>       // Для использования класса string
#include <locale>       // Для локализации
#include <clocale>      // Для C-локализации
#include <windows.h>    // Для Windows-специфичных функций
using namespace std;    // Использование стандартного пространства имен

/**
 * Функция шифрования файла с использованием классов потоков C++
 * @param infile  - имя исходного файла
 * @param outfile - имя выходного файла (зашифрованного)
 * @param key     - ключ шифрования
 * @return true при успехе, false при ошибке
 * 
 * Использует XOR-шифрование с циклическим ключом
 */
bool encryptFile(const string& infile, const string& outfile, const string& key)
{
    // Открываем входной файл в бинарном режиме для чтения
    // ios::binary предотвращает преобразование символов (например, переводов строк)
    ifstream in(infile, ios::binary);
    if (!in.is_open())
    {
        cerr << "Ошибка: не удалось открыть входной файл " << infile << endl;
        return false;
    }
    
    // Открываем выходной файл в бинарном режиме для записи
    ofstream out(outfile, ios::binary);
    if (!out.is_open())
    {
        cerr << "Ошибка: не удалось создать выходной файл " << outfile << endl;
        in.close();
        return false;
    }
    
    int key_len = key.length();  // Длина ключа
    int key_pos = 0;              // Текущая позиция в ключе
    long total_bytes = 0;         // Счетчик обработанных байт
    
    // Чтение и шифрование по одному символу
    char c;
    // in.get(c) - читает один символ из файла, возвращает ссылку на поток
    // В контексте while преобразуется в bool: true если чтение успешно
    while (in.get(c))
    {
        // XOR шифрование: символ XOR символ ключа
        // Свойство XOR: (a XOR b) XOR b = a (для расшифровки)
        char encrypted = c ^ key[key_pos];
        
        // Запись зашифрованного байта
        out.put(encrypted);
        
        // Циклический переход по ключу (используем остаток от деления)
        key_pos = (key_pos + 1) % key_len;
        total_bytes++;
    }
    
    // Проверка на ошибки ввода-вывода
    // bad() возвращает true при фатальной ошибке (например, диск полон)
    if (in.bad() || out.bad())
    {
        cerr << "Ошибка при чтении/записи файла" << endl;
        in.close();
        out.close();
        return false;
    }
    
    // Закрываем файлы (close() вызывается автоматически в деструкторе,
    // но явный вызов позволяет проверить ошибки при закрытии)
    in.close();
    out.close();
    
    cout << "Обработано " << total_bytes << " байт" << endl;
    return true;
}

/**
 * Функция для сравнения двух файлов
 * @param file1 - первый файл
 * @param file2 - второй файл
 * @return true если файлы идентичны, иначе false
 * 
 * Используется для проверки правильности шифрования/расшифровки
 */
bool compareFiles(const string& file1, const string& file2)
{
    // Открываем оба файла в бинарном режиме
    ifstream f1(file1, ios::binary);
    ifstream f2(file2, ios::binary);
    
    if (!f1.is_open() || !f2.is_open())
    {
        cerr << "Ошибка открытия файлов для сравнения" << endl;
        return false;
    }
    
    char c1, c2;
    long pos = 0;  // Позиция в файле для вывода при несовпадении
    
    // Читаем по одному символу из обоих файлов
    while (f1.get(c1) && f2.get(c2))
    {
        if (c1 != c2)  // Если символы не совпадают
        {
            cout << "Файлы различаются на позиции " << pos << endl;
            f1.close();
            f2.close();
            return false;
        }
        pos++;
    }
    
    // Проверка на разную длину файлов
    // Если после цикла один из файлов еще содержит данные
    if (f1.get(c1) || f2.get(c2))
    {
        cout << "Файлы имеют разный размер" << endl;
        f1.close();
        f2.close();
        return false;
    }
    
    f1.close();
    f2.close();
    cout << "Файлы идентичны (" << pos << " байт)" << endl;
    return true;
}

/**
 * Главная функция программы
 * Демонстрирует работу с файловыми потоками C++
 * Поддерживает два режима: командная строка и интерактивный ввод
 */
int main(int argc, char* argv[])
{
    // Настройка кодировки для поддержки русского языка
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    setlocale(LC_ALL, "ru_RU.UTF-8");
    
    cout << "===== ШИФРАТОР ФАЙЛОВ (с использованием классов потоков) =====\n\n";
    
    string infile, outfile, key;  // Используем string вместо char[]
    
    // ===== ПОЛУЧЕНИЕ ПАРАМЕТРОВ =====
    // argc (argument count) - количество аргументов командной строки
    // argv (argument vector) - массив строк-аргументов
    if (argc >= 4)
    {
        // Режим командной строки: параметры переданы при запуске
        infile = argv[1];   // Первый аргумент: входной файл
        outfile = argv[2];  // Второй аргумент: выходной файл
        key = argv[3];      // Третий аргумент: ключ
        
        cout << "Параметры из командной строки:\n";
        cout << "  Входной файл: " << infile << endl;
        cout << "  Выходной файл: " << outfile << endl;
        cout << "  Ключ: " << key << endl;
        cout << "  Длина ключа: " << key.length() << endl;
    }
    else
    {
        // Интерактивный режим: запрашиваем параметры у пользователя
        cout << "Использование: " << argv[0] << " <входной_файл> <выходной_файл> <ключ>\n";
        cout << "Пример: " << argv[0] << " input.txt encrypted.txt mykey123\n\n";
        
        cout << "Введите имя исходного файла: ";
        cin >> infile;      // Ввод имени файла
        
        cout << "Введите имя выходного файла: ";
        cin >> outfile;     // Ввод имени выходного файла
        
        cout << "Введите ключ шифрования: ";
        cin >> key;         // Ввод ключа
    }
    
    // ===== ШИФРОВАНИЕ =====
    cout << "\n--- Шифрование ---\n";
    cout << "Шифрование " << infile << " -> " << outfile << " с ключом '" << key << "'\n";
    
    if (!encryptFile(infile, outfile, key))
    {
        cerr << "Ошибка при шифровании!" << endl;
        return 1;
    }
    
    // ===== РАСШИФРОВКА =====
    // Создаем имя для проверочного файла (конкатенация строк через +)
    string decfile = "decrypted_" + infile;
    
    // Расшифровка - повторное применение XOR с тем же ключом
    // Благодаря свойству XOR, повторное шифрование расшифровывает файл
    cout << "\n--- Расшифровка ---\n";
    cout << "Расшифровка " << outfile << " -> " << decfile << endl;
    
    if (!encryptFile(outfile, decfile, key))
    {
        cerr << "Ошибка при расшифровке!" << endl;
        return 1;
    }
    
    // ===== ПРОВЕРКА =====
    cout << "\n--- Проверка ---\n";
    if (compareFiles(infile, decfile))
    {
        cout << "✓ Шифрование работает правильно!\n";
        cout << "  Исходный и расшифрованный файлы идентичны.\n";
    }
    else
    {
        cout << "✗ Ошибка: файлы различаются!\n";
    }
    
    // ===== РЕЗУЛЬТАТЫ =====
    cout << "\nРезультаты:\n";
    cout << "  Зашифрованный файл: " << outfile << endl;
    cout << "  Расшифрованный файл: " << decfile << endl;
    
    return 0;  // Успешное завершение
}