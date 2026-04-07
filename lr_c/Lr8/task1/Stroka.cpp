#include "Stroka.h"

// Конструктор по умолчанию
Stroka::Stroka()
{
    str[0] = '\0';
    cout << "Конструктор по умолчанию\n";
}

// Конструктор из C-строки (теперь const char*)
Stroka::Stroka(const char* string)
{
    if(string) {
        strncpy(str, string, 79);
        str[79] = '\0';  // гарантируем завершающий ноль
    } else {
        str[0] = '\0';
    }
    cout << "Конструктор из C-строки: " << str << endl;
}

// Конструктор копирования
Stroka::Stroka(const Stroka& s)
{
    strcpy(str, s.str);
    cout << "Конструктор копирования: " << str << endl;
}

// Деструктор
Stroka::~Stroka()
{
    cout << "Деструктор: " << str << endl;
}

// Перегрузка оператора присваивания
Stroka& Stroka::operator=(const Stroka& s)
{
    cout << "Оператор присваивания: " << str << " = " << s.str << endl;
    
    if(this != &s)  // защита от самоприсваивания
    {
        strcpy(str, s.str);
    }
    return *this;
}

// Перегрузка оператора сцепления (конкатенации) - теперь возвращает новый объект
Stroka Stroka::operator+(const Stroka& s) const
{
    cout << "Оператор сцепления: " << str << " + " << s.str << endl;
    
    Stroka result;
    
    // Проверка на переполнение
    if(strlen(str) + strlen(s.str) < 80)
    {
        strcpy(result.str, str);
        strcat(result.str, s.str);
    }
    else
    {
        cout << "Ошибка: результирующая строка слишком длинная!\n";
        strcpy(result.str, str);  // копируем только первую строку
    }
    
    return result;
}

// Перегрузка оператора сравнения - теперь const
int Stroka::operator==(const Stroka& s) const
{
    cout << "Оператор сравнения: " << str << " == " << s.str << " -> ";
    int result = (strcmp(str, s.str) == 0);
    cout << (result ? "true" : "false") << endl;
    return result ? 1 : 0;
}

// Метод для определения длины строки - теперь const
int Stroka::dlina() const
{
    return strlen(str);
}

// Перегрузка оператора вывода <<
ostream& operator<<(ostream& os, const Stroka& s)
{
    os << s.str;
    return os;
}

// Перегрузка оператора ввода >>
istream& operator>>(istream& is, Stroka& s)
{
    // Используем getline для безопасного ввода
    is.getline(s.str, 80);
    return is;
}