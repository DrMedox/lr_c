#include <iostream>     // Для ввода-вывода (cout)
#include <conio.h>      // Для kbhit() и getch() (консольный ввод)
#include <windows.h>    // Для работы с консолью Windows
#include <cstdlib>      // Для rand(), srand(), system()
#include <ctime>        // Для time()
#include <locale>       // Для локализации
#include <clocale>      // Для C-локализации
#include <cmath>        // Для atan2 (арктангенс)
#include <vector>       // Для vector (не используется, но подключен)
using namespace std;

// ==================== КЛАСС ДЛЯ УПРАВЛЕНИЯ ЦВЕТОМ ====================
/**
 * Класс ConsoleColor - статический класс для работы с цветом в консоли
 * Содержит только статические методы, не требует создания объектов
 */
class ConsoleColor {
public:
    /**
     * Устанавливает цвет текста в консоли
     * @param color - номер цвета (1-15)
     * 
     * Цвета в консоли Windows:
     * 1 - синий, 2 - зеленый, 3 - голубой, 4 - красный,
     * 5 - фиолетовый, 6 - желтый, 7 - белый, 8 - серый,
     * 9 - ярко-синий, 10 - ярко-зеленый, и т.д.
     */
    static void SetColor(int color) {
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
    }
    
    /**
     * Возвращает случайный цвет из набора ярких цветов
     * @return номер случайного цвета
     */
    static int GetRandomColor() {
        // Набор ярких цветов (1-15, кроме черного)
        int colors[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};
        return colors[rand() % 15];
    }
};

// ==================== БАЗОВЫЙ КЛАСС ТОЧКА (РАСШИРЕННАЯ ВЕРСИЯ) ====================
/**
 * Класс Point - базовая точка с новыми возможностями
 * Добавлены: сектор видимости, вращение, пульсация, смена цвета
 */
class Point {
protected:
    int X, Y;           // Координаты точки
    int Cvet;           // Цвет
    int startAngle, endAngle;  // Начальный и конечный угол сектора (в градусах 0-360)
    int angleSpeed;      // Скорость вращения сектора
    
public:
    /**
     * Конструктор по умолчанию
     * Устанавливает начальные значения углов
     */
    Point() : startAngle(0), endAngle(360), angleSpeed(5) {}
    
    /**
     * Виртуальная функция инициализации
     * @param XN - координата X
     * @param YN - координата Y
     * @param Color - цвет
     */
    virtual void Init(int XN, int YN, int Color) {
        X = XN;
        Y = YN;
        Cvet = Color;
    }
    
    /**
     * Виртуальная функция отображения с учетом цвета
     * Устанавливает цвет, выводит точку, возвращает белый цвет
     */
    virtual void Show() {
        ConsoleColor::SetColor(Cvet);    // Устанавливаем цвет точки
        gotoxy(X, Y);                     // Перемещаем курсор
        cout << "*";                       // Выводим символ
        ConsoleColor::SetColor(7);         // Возвращаем белый цвет (7)
    }
    
    /**
     * Виртуальная функция скрытия точки
     */
    virtual void Hide() {
        gotoxy(X, Y);
        cout << " ";  // Пробел стирает символ
    }
    
    /**
     * Получение текущих координат
     * @param XL - ссылка для сохранения X
     * @param YL - ссылка для сохранения Y
     */
    void Locat(int& XL, int& YL) {
        XL = X;
        YL = Y;
    }
    
    /**
     * Метод для изменения сектора (вращение)
     * @param delta - угол поворота в градусах
     * 
     * Сдвигает начальный и конечный угол на delta
     * Использует % 360 для циклического вращения
     */
    void ChangeSector(int delta) {
        startAngle = (startAngle + delta) % 360;
        endAngle = (endAngle + delta) % 360;
    }
    
    /**
     * Метод для сужения/расширения сектора
     * @param delta - изменение размера сектора
     * 
     * Изменяет конечный угол, ограничивая размер сектора
     * от 30 до 360 градусов
     */
    void ResizeSector(int delta) {
        endAngle += delta;
        // Ограничиваем максимальный размер сектора
        if(endAngle - startAngle > 360) endAngle = startAngle + 360;
        // Ограничиваем минимальный размер сектора
        if(endAngle - startAngle < 30) endAngle = startAngle + 30;
    }
    
    /**
     * Метод для смены цвета на случайный
     */
    void ChangeColor() {
        Cvet = ConsoleColor::GetRandomColor();
    }
    
    /**
     * Виртуальная функция полета с эффектами
     * @param Cost - коэффициент скорости/амплитуды
     * 
     * Добавлены случайные эффекты при движении:
     * - Смена цвета (30% вероятность)
     * - Изменение размера сектора (20% вероятность)
     * - Вращение сектора (20% вероятность)
     */
    virtual void Fly(int Cost) {
        int XX, YY;
        
        Show();  // Показываем начальную позицию
        srand(time(NULL));  // Инициализация генератора случайных чисел
        
        do {
            Locat(XX, YY);  // Получаем текущие координаты
            
            // Случайное перемещение
            XX = XX + (int)(((rand() % 100 / 100.0) - 0.5) * Cost);
            YY = YY + (int)(((rand() % 100 / 100.0) - 0.5) * Cost);
            
            // Проверка границ экрана
            if(XX < 1) XX = 1;
            if(XX > 79) XX = 79;
            if(YY < 1) YY = 1;
            if(YY > 24) YY = 24;
            
            Hide();          // Скрываем старую позицию
            X = XX;          // Обновляем координаты
            Y = YY;
            
            // ===== СЛУЧАЙНЫЕ ЭФФЕКТЫ ПРИ ДВИЖЕНИИ =====
            // Смена цвета с вероятностью 30%
            if(rand() % 10 < 3) {
                ChangeColor();
            }
            
            // Изменение размера сектора с вероятностью 20%
            if(rand() % 10 < 2) {
                ResizeSector((rand() % 20) - 10);  // от -10 до +9
            }
            
            // Вращение сектора с вероятностью 20%
            if(rand() % 10 < 2) {
                ChangeSector(angleSpeed);
            }
            
            Show();          // Показываем в новой позиции
            Sleep(200);      // Задержка 200 мс
            
        } while (!kbhit());  // Продолжаем до нажатия клавиши
        
        getch();  // Очищаем буфер клавиатуры
    }
    
    /**
     * Функция для позиционирования курсора в консоли
     */
    void gotoxy(int x, int y) {
        COORD coord;
        coord.X = x;
        coord.Y = y;
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
    }
};

// ==================== КЛАСС КРУГ С СЕКТОРОМ ====================
/**
 * Класс Krug - круг с возможностью отображения только сектора
 * Наследует от Point, добавляет радиус
 * Переопределяет Show() для рисования сектора круга
 */
class Krug : public Point {
protected:
    int Radius;  // Радиус круга
    
public:
    /**
     * Инициализация круга
     * @param XN - центр X
     * @param YN - центр Y
     * @param R - радиус
     * @param Color - цвет
     */
    virtual void Init(int XN, int YN, int R, int Color) {
        Point::Init(XN, YN, Color);
        Radius = R;
        Show();
    }
    
    /**
     * Переопределенный метод отображения круга
     * Рисует круг, но только в пределах текущего сектора
     * Использует два слоя: граница (*) и внутренность (o)
     */
    virtual void Show() {
        ConsoleColor::SetColor(Cvet);  // Устанавливаем цвет
        
        // ===== РИСУЕМ ГРАНИЦУ КРУГА =====
        for(int i = -Radius; i <= Radius; i++) {
            for(int j = -Radius; j <= Radius; j++) {
                int dist2 = i*i + j*j;  // Квадрат расстояния от центра
                
                // Проверяем, что точка лежит на границе круга
                if(dist2 <= Radius*Radius && dist2 > (Radius-1)*(Radius-1)) {
                    
                    // Вычисляем угол точки в радианах и преобразуем в градусы
                    double angle_rad = atan2(i, j);  // atan2(y, x) дает угол
                    int angle = (int)(angle_rad * 180 / 3.14159 + 180);
                    
                    // Нормализация угла в диапазон 0-359
                    while(angle < 0) angle += 360;
                    while(angle >= 360) angle -= 360;
                    
                    // Проверяем, попадает ли угол в текущий сектор
                    // Случай 1: startAngle <= endAngle (обычный сектор)
                    if(startAngle <= endAngle) {
                        if(angle >= startAngle && angle <= endAngle) {
                            gotoxy(X + j, Y + i);
                            cout << "*";  // Граница
                        }
                    } 
                    // Случай 2: startAngle > endAngle (сектор через 0)
                    else {
                        if(angle >= startAngle || angle <= endAngle) {
                            gotoxy(X + j, Y + i);
                            cout << "*";  // Граница
                        }
                    }
                }
            }
        }
        
        // ===== РИСУЕМ ВНУТРЕННОСТЬ КРУГА =====
        for(int i = -(Radius-1); i <= (Radius-1); i++) {
            for(int j = -(Radius-1); j <= (Radius-1); j++) {
                int dist2 = i*i + j*j;
                
                // Точки внутри круга (не на границе)
                if(dist2 <= (Radius-1)*(Radius-1) && dist2 > 0) {
                    
                    double angle_rad = atan2(i, j);
                    int angle = (int)(angle_rad * 180 / 3.14159 + 180);
                    
                    while(angle < 0) angle += 360;
                    while(angle >= 360) angle -= 360;
                    
                    // Проверка попадания в сектор
                    if(startAngle <= endAngle) {
                        if(angle >= startAngle && angle <= endAngle) {
                            gotoxy(X + j, Y + i);
                            cout << "o";  // Внутренность
                        }
                    } else {
                        if(angle >= startAngle || angle <= endAngle) {
                            gotoxy(X + j, Y + i);
                            cout << "o";  // Внутренность
                        }
                    }
                }
            }
        }
        
        ConsoleColor::SetColor(7);  // Возвращаем белый цвет
    }
    
    /**
     * Метод для скрытия круга
     */
    virtual void Hide() {
        // Стираем весь круг
        for(int i = -Radius; i <= Radius; i++) {
            for(int j = -Radius; j <= Radius; j++) {
                if(i*i + j*j <= Radius*Radius) {
                    gotoxy(X + j, Y + i);
                    cout << " ";
                }
            }
        }
    }
    
    /**
     * Специальный метод для полета с эффектами
     * @param Cost - коэффициент скорости
     * 
     * Демонстрирует:
     * - Смену цвета (каждые 3 шага)
     * - Пульсацию сектора (каждые 5 шагов)
     * - Вращение сектора (каждые 7 шагов)
     */
    void FlyWithEffects(int Cost) {
        int XX, YY;
        int effectTimer = 0;  // Счетчик для эффектов
        
        Show();
        srand(time(NULL));
        
        do {
            Locat(XX, YY);
            
            // Перемещение
            XX = XX + (int)(((rand() % 100 / 100.0) - 0.5) * Cost);
            YY = YY + (int)(((rand() % 100 / 100.0) - 0.5) * Cost);
            
            // Проверка границ
            if(XX < 1) XX = 1;
            if(XX > 79) XX = 79;
            if(YY < 1) YY = 1;
            if(YY > 24) YY = 24;
            
            Hide();
            X = XX;
            Y = YY;
            
            effectTimer++;  // Увеличиваем счетчик
            
            // ===== ПЛАНОВЫЕ ЭФФЕКТЫ ПО ТАЙМЕРУ =====
            // Смена цвета каждые 3 шага
            if(effectTimer % 3 == 0) {
                ChangeColor();
            }
            
            // Пульсация сектора каждые 5 шагов
            if(effectTimer % 5 == 0) {
                static int pulseDir = 1;  // Направление пульсации
                ResizeSector(10 * pulseDir);
                // Меняем направление при достижении границ
                if(endAngle - startAngle > 300) pulseDir = -1;
                if(endAngle - startAngle < 60) pulseDir = 1;
            }
            
            // Вращение сектора каждые 7 шагов
            if(effectTimer % 7 == 0) {
                ChangeSector(angleSpeed);
            }
            
            Show();
            Sleep(200);
            
        } while (!kbhit());
        
        getch();
    }
};

// ==================== КЛАСС КОЛЬЦО С СЕКТОРОМ ====================
/**
 * Класс Ring - кольцо с сектором
 * Наследует от Krug, добавляет толщину Width
 */
class Ring : public Krug {
    int Width;  // Толщина кольца
    
public:
    /**
     * Инициализация кольца
     * @param XN - центр X
     * @param YN - центр Y
     * @param R - внешний радиус
     * @param Color - цвет
     * @param Wid - толщина
     */
    void Init(int XN, int YN, int R, int Color, int Wid) {
        Width = Wid;
        Krug::Init(XN, YN, R, Color);
    }
    
    void CRing() {}  // Конструктор-заглушка
    
    /**
     * Переопределенный метод отображения кольца
     * Рисует только кольцо (область между внешним и внутренним радиусом)
     * в пределах текущего сектора
     */
    virtual void Show() {
        ConsoleColor::SetColor(Cvet);
        
        // Рисуем кольцо с сектором
        for(int i = -Radius; i <= Radius; i++) {
            for(int j = -Radius; j <= Radius; j++) {
                int dist2 = i*i + j*j;
                // Точки, попадающие в кольцо (между внешним и внутренним радиусом)
                if(dist2 <= Radius*Radius && dist2 >= (Radius-Width)*(Radius-Width)) {
                    
                    double angle_rad = atan2(i, j);
                    int angle = (int)(angle_rad * 180 / 3.14159 + 180);
                    
                    while(angle < 0) angle += 360;
                    while(angle >= 360) angle -= 360;
                    
                    // Проверка попадания в сектор
                    if(startAngle <= endAngle) {
                        if(angle >= startAngle && angle <= endAngle) {
                            gotoxy(X + j, Y + i);
                            cout << "*";
                        }
                    } else {
                        if(angle >= startAngle || angle <= endAngle) {
                            gotoxy(X + j, Y + i);
                            cout << "*";
                        }
                    }
                }
            }
        }
        
        ConsoleColor::SetColor(7);
    }
    
    /**
     * Метод для демонстрации всех эффектов
     * @param Cost - коэффициент скорости
     * 
     * Использует switch для разных эффектов на каждом шаге
     */
    void FlyWithAllEffects(int Cost) {
        int XX, YY;
        int effectStep = 0;  // Счетчик шагов
        
        Show();
        srand(time(NULL));
        
        do {
            Locat(XX, YY);
            
            // Перемещение
            XX = XX + (int)(((rand() % 100 / 100.0) - 0.5) * Cost);
            YY = YY + (int)(((rand() % 100 / 100.0) - 0.5) * Cost);
            
            if(XX < 1) XX = 1;
            if(XX > 79) XX = 79;
            if(YY < 1) YY = 1;
            if(YY > 24) YY = 24;
            
            Hide();
            X = XX;
            Y = YY;
            
            effectStep++;
            
            // ===== РАЗНЫЕ ЭФФЕКТЫ НА РАЗНЫХ ШАГАХ =====
            switch(effectStep % 12) {
                case 0: case 6:
                    ChangeColor();  // Смена цвета
                    break;
                case 1: case 7:
                    ResizeSector(15);  // Расширение сектора
                    break;
                case 2: case 8:
                    ResizeSector(-10);  // Сужение сектора
                    break;
                case 3: case 9:
                    ChangeSector(30);  // Вращение по часовой
                    break;
                case 4: case 10:
                    ChangeSector(-20);  // Вращение против часовой
                    break;
                case 5: case 11:
                    // Комбинация эффектов
                    ChangeColor();
                    ResizeSector(5);
                    ChangeSector(15);
                    break;
            }
            
            Show();
            Sleep(200);
            
        } while (!kbhit());
        
        getch();
    }
};

/**
 * Главная функция программы
 * Демонстрирует все возможности классов с эффектами
 */
int main() {
    // Настройка консоли
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    setlocale(LC_ALL, "ru_RU.UTF-8");
    system("cls");
    
    // Скрываем курсор
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
    
    cout << "===== ЛАБОРАТОРНАЯ РАБОТА №7 ЗАДАНИЕ 2 =====\n";
    cout << "Демонстрация сужения/расширения сектора и смены цветов\n\n";
    cout << "Эффекты:\n";
    cout << "  - Смена цветов при движении\n";
    cout << "  - Вращение сектора\n";
    cout << "  - Пульсация сектора (сужение/расширение)\n";
    cout << "  - Комбинация эффектов\n\n";
    cout << "Нажмите любую клавишу для начала...\n";
    getch();
    system("cls");
    
    // Создаем объекты
    Krug TestKrug;
    Ring TestRing;
    
    // Инициализация
    TestKrug.Init(20, 12, 8, 12);     // круг: x=20, y=12, радиус=8, цвет=12
    TestRing.CRing();
    TestRing.Init(50, 12, 10, 10, 3);  // кольцо: x=50, y=12, радиус=10, цвет=10, толщина=3
    
    cout << "Демонстрация 1: Круг с пульсирующим сектором\n";
    cout << "Нажмите любую клавишу для остановки...\n";
    TestKrug.FlyWithEffects(3);
    
    system("cls");
    cout << "Демонстрация 2: Кольцо с комбинированными эффектами\n";
    cout << "Нажмите любую клавишу для остановки...\n";
    TestRing.FlyWithAllEffects(3);
    
    system("cls");
    cout << "Демонстрация 3: Обычный полет круга (для сравнения)\n";
    cout << "Нажмите любую клавишу для остановки...\n";
    TestKrug.Fly(3);
    
    // Очистка
    system("cls");
    TestKrug.Hide();
    TestRing.Hide();
    
    cout << "Программа завершена. Нажмите любую клавишу...\n";
    getch();
    system("cls");
    
    return 0;
}