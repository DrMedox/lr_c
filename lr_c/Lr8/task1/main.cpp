#include <iostream>
#include "Stroka.h"
#include <locale>
#include <clocale>
#include <windows.h>
using namespace std;

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    setlocale(LC_ALL, "ru_RU.UTF-8");
    
    // Тест 1: Ввод и вывод через операторы
    cout << "Тест 1: Ввод и вывод через операторы << и >>\n";
    Stroka s1;
    cout << "Введите строку (используя оператор >>): ";
    cin >> s1;  // используется operator>>
    cout << "Вы ввели (используя оператор <<): " << s1 << endl << endl;
    
    // Тест 2: Создание объектов
    cout << "Тест 2: Создание объектов\n";
    Stroka s2("Привет");
    Stroka s3(" мир");
    
    // Тест 3: Вывод через оператор
    cout << "s2 = " << s2 << endl;
    cout << "s3 = " << s3 << endl;
    cout << "Длина s2 = " << s2.dlina() << endl << endl;
    
    // Тест 4: Конкатенация и вывод
    cout << "Тест 3: Конкатенация\n";
    Stroka s4 = s2 + s3;
    cout << "s4 = s2 + s3 = " << s4 << endl;
    cout << "Длина s4 = " << s4.dlina() << endl << endl;
    
    // Тест 5: Сравнение
    cout << "Тест 4: Сравнение\n";
    Stroka s5("Привет мир");
    cout << "s5 = " << s5 << endl;
    
    if(s4 == s5) {
        cout << "s4 и s5 равны" << endl;
    } else {
        cout << "s4 и s5 не равны" << endl;
    }
    cout << endl;
    
    // Тест 6: Массив объектов
    cout << "Тест 5: Массив объектов\n";
    Stroka arr[3];
    cout << "Введите 3 строки (каждая на новой строке):\n";
    for(int i = 0; i < 3; i++) {
        cout << "Строка " << i+1 << ": ";
        cin >> arr[i];
    }
    
    cout << "\nВведенные строки:\n";
    for(int i = 0; i < 3; i++) {
        cout << "arr[" << i << "] = " << arr[i] << endl;
    }
    cout << endl;
    
    // Тест 7: Цепочка операций
    cout << "Тест 6: Цепочка операций\n";
    Stroka a("C++"), b(" "), c("Programming");
    Stroka d = a + b + c;
    cout << "a + b + c = " << d << endl;
    cout << "Длина = " << d.dlina() << endl;
    
    return 0;
}