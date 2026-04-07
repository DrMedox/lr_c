// Подключение заголовочных файлов
#include <iostream>   // Для ввода/вывода (cout, endl)
#include <iomanip>    // Для манипуляторов вывода (setw, fixed, setprecision)
#include <locale>     // Для локализации
#include <clocale>    // Для C-локализации
#include <windows.h>  // Для Windows-специфичных функций (SetConsoleOutputCP)
#include <cstdlib>    // Для rand() и srand()
#include <ctime>      // Для time()
#include <cmath>      // Для математических функций (abs())
using namespace std;  // Использование стандартного пространства имен

// Макрос для определения размера матрицы
#define N 5  // Задаем размер квадратной матрицы 5x5

// ==================== ПРОТОТИПЫ ФУНКЦИЙ ====================
// Все функции принимают двумерный массив размером NxN

// Минимум и максимум всей матрицы
float minMatrix(float m[N][N]);           // Поиск минимального элемента
float maxMatrix(float m[N][N]);           // Поиск максимального элемента

// Экстремумы треугольных частей матрицы
float maxLowerTriangular(float m[N][N]);  // Максимум в нижнем треугольнике (включая диагональ)
float maxUpperTriangular(float m[N][N]);  // Максимум в верхнем треугольнике (включая диагональ)
float minLowerTriangular(float m[N][N]);  // Минимум в нижнем треугольнике
float minUpperTriangular(float m[N][N]);  // Минимум в верхнем треугольнике

// Диагонали матрицы
float minMainDiagonal(float m[N][N]);      // Минимум на главной диагонали
float maxMainDiagonal(float m[N][N]);      // Максимум на главной диагонали
float minSecondaryDiagonal(float m[N][N]); // Минимум на второстепенной диагонали
float maxSecondaryDiagonal(float m[N][N]); // Максимум на второстепенной диагонали

// Средние арифметические
float averageMatrix(float m[N][N]);                 // Среднее арифметическое всей матрицы
float averageLowerTriangular(float m[N][N]);        // Среднее арифметическое нижнего треугольника
float averageUpperTriangular(float m[N][N]);        // Среднее арифметическое верхнего треугольника

// Статистика по строкам и столбцам
void sumRows(float m[N][N], float sums[N]);         // Суммы элементов каждой строки
void sumColumns(float m[N][N], float sums[N]);      // Суммы элементов каждого столбца
void minRows(float m[N][N], float mins[N]);         // Минимумы в каждой строке
void minColumns(float m[N][N], float mins[N]);      // Минимумы в каждом столбце
void maxRows(float m[N][N], float maxs[N]);         // Максимумы в каждой строке
void maxColumns(float m[N][N], float maxs[N]);      // Максимумы в каждом столбце
void averageRows(float m[N][N], float avgs[N]);     // Средние арифметические по строкам
void averageColumns(float m[N][N], float avgs[N]);  // Средние арифметические по столбцам

// Суммы треугольных частей
float sumLowerTriangular(float m[N][N]);  // Сумма элементов нижнего треугольника
float sumUpperTriangular(float m[N][N]);  // Сумма элементов верхнего треугольника

// Поиск элемента, ближайшего к среднему арифметическому
// Параметры передаются по ссылке (&), чтобы вернуть несколько значений
void findClosestToAverage(float m[N][N], float &value, int &row, int &col);

// ========================== ГЛАВНАЯ ФУНКЦИЯ ==========================
int main()
{
    // Настройка кодировки консоли для поддержки русского языка
    SetConsoleOutputCP(CP_UTF8);  // Установка UTF-8 для вывода
    SetConsoleCP(CP_UTF8);        // Установка UTF-8 для ввода
    setlocale(LC_ALL, "ru_RU.UTF-8");  // Установка русской локали
    
    float m[N][N];  // Объявление двумерного массива (матрицы) размером N x N
    int i, j;       // Переменные для циклов (счетчики строк и столбцов)
    
    // Инициализация генератора случайных чисел
    srand(time(NULL));  // time(NULL) возвращает текущее время, 
                        // что обеспечивает разные случайные числа при каждом запуске
    
    // Заполнение матрицы случайными числами
    for(i = 0; i < N; i++)           // Цикл по строкам
        for(j = 0; j < N; j++)       // Цикл по столбцам
            m[i][j] = rand() / 10.0; // rand() генерирует целое число от 0 до RAND_MAX
                                     // Делим на 10.0, чтобы получить числа с плавающей точкой
    
    // Вывод матрицы на экран
    cout << "Матрица " << N << "x" << N << ":\n";
    for(i = 0; i < N; i++)           // Цикл по строкам
    {
        for(j = 0; j < N; j++)       // Цикл по столбцам
            // Форматированный вывод:
            // setw(8) - ширина поля 8 символов
            // fixed - вывод в фиксированном формате
            // setprecision(2) - два знака после запятой
            cout << setw(8) << fixed << setprecision(2) << m[i][j];
        cout << endl;  // Переход на новую строку после вывода всех элементов строки
    }
    cout << endl;
    
    // ==================== ВЫЗОВ ВСЕХ ФУНКЦИЙ ====================
    
    // 1. Минимум и максимум всей матрицы
    cout << "1. Минимум матрицы: " << minMatrix(m) << endl;
    cout << "2. Максимум матрицы: " << maxMatrix(m) << endl;
    
    // 2. Максимумы треугольных частей
    cout << "3. Максимум нижнетреугольной части: " << maxLowerTriangular(m) << endl;
    cout << "4. Максимум верхнетреугольной части: " << maxUpperTriangular(m) << endl;
    
    // 3. Минимумы треугольных частей
    cout << "5. Минимум нижнетреугольной части: " << minLowerTriangular(m) << endl;
    cout << "6. Минимум верхнетреугольной части: " << minUpperTriangular(m) << endl;
    
    // 4. Диагонали
    cout << "7. Минимум главной диагонали: " << minMainDiagonal(m) << endl;
    cout << "8. Максимум главной диагонали: " << maxMainDiagonal(m) << endl;
    cout << "9. Минимум второстепенной диагонали: " << minSecondaryDiagonal(m) << endl;
    cout << "10. Максимум второстепенной диагонали: " << maxSecondaryDiagonal(m) << endl;
    
    // 5. Средние арифметические
    cout << "11. Среднее арифметическое матрицы: " << averageMatrix(m) << endl;
    cout << "12. Среднее арифметическое нижнетреугольной части: " 
         << averageLowerTriangular(m) << endl;
    cout << "13. Среднее арифметическое верхнетреугольной части: " 
         << averageUpperTriangular(m) << endl;
    
    // 6. Суммы строк и столбцов
    float rowSums[N], colSums[N];  // Массивы для хранения сумм
    sumRows(m, rowSums);           // Заполнение массива суммами строк
    sumColumns(m, colSums);        // Заполнение массива суммами столбцов
    
    cout << "\n14. Суммы строк:" << endl;
    for(i = 0; i < N; i++)
        cout << "  Строка " << i << ": " << rowSums[i] << endl;
    
    cout << "\n15. Суммы столбцов:" << endl;
    for(i = 0; i < N; i++)
        cout << "  Столбец " << i << ": " << colSums[i] << endl;
    
    // 7. Минимальные значения строк и столбцов
    float rowMins[N], colMins[N];
    minRows(m, rowMins);
    minColumns(m, colMins);
    
    cout << "\n16. Минимальные значения строк:" << endl;
    for(i = 0; i < N; i++)
        cout << "  Строка " << i << ": " << rowMins[i] << endl;
    
    cout << "\n17. Минимальные значения столбцов:" << endl;
    for(i = 0; i < N; i++)
        cout << "  Столбец " << i << ": " << colMins[i] << endl;
    
    // 8. Максимальные значения строк и столбцов
    float rowMaxs[N], colMaxs[N];
    maxRows(m, rowMaxs);
    maxColumns(m, colMaxs);
    
    cout << "\n18. Максимальные значения строк:" << endl;
    for(i = 0; i < N; i++)
        cout << "  Строка " << i << ": " << rowMaxs[i] << endl;
    
    cout << "\n19. Максимальные значения столбцов:" << endl;
    for(i = 0; i < N; i++)
        cout << "  Столбец " << i << ": " << colMaxs[i] << endl;
    
    // 9. Средние арифметические строк и столбцов
    float rowAvgs[N], colAvgs[N];
    averageRows(m, rowAvgs);
    averageColumns(m, colAvgs);
    
    cout << "\n20. Средние арифметические строк:" << endl;
    for(i = 0; i < N; i++)
        cout << "  Строка " << i << ": " << rowAvgs[i] << endl;
    
    cout << "\n21. Средние арифметические столбцов:" << endl;
    for(i = 0; i < N; i++)
        cout << "  Столбец " << i << ": " << colAvgs[i] << endl;
    
    // 10. Суммы треугольных частей
    cout << "\n22. Сумма нижнетреугольной части: " << sumLowerTriangular(m) << endl;
    cout << "23. Сумма верхнетреугольной части: " << sumUpperTriangular(m) << endl;
    
    // 11. Элемент, ближайший к среднему арифметическому
    float closestValue;   // Значение элемента
    int closestRow;       // Индекс строки
    int closestCol;       // Индекс столбца
    
    // Передаем переменные по ссылке, чтобы функция могла их изменить
    findClosestToAverage(m, closestValue, closestRow, closestCol);
    
    cout << "\n24. Элемент, наиболее близкий к среднему арифметическому:" << endl;
    cout << "    Значение: " << closestValue << endl;
    cout << "    Позиция: [" << closestRow << "][" << closestCol << "]" << endl;
    
    return 0;  // Успешное завершение программы
}

// ==================== РЕАЛИЗАЦИЯ ФУНКЦИЙ ====================

// 1. Минимум матрицы
float minMatrix(float m[N][N])
{
    float minVal = m[0][0];  // Инициализируем минимум первым элементом
    for(int i = 0; i < N; i++)        // Проход по всем строкам
        for(int j = 0; j < N; j++)    // Проход по всем столбцам
            if(m[i][j] < minVal)      // Если найден элемент меньше текущего минимума
                minVal = m[i][j];      // Обновляем минимум
    return minVal;  // Возвращаем найденный минимум
}

// 2. Максимум матрицы
float maxMatrix(float m[N][N])
{
    float maxVal = m[0][0];  // Инициализируем максимум первым элементом
    for(int i = 0; i < N; i++)        
        for(int j = 0; j < N; j++)    
            if(m[i][j] > maxVal)      // Если найден элемент больше текущего максимума
                maxVal = m[i][j];      // Обновляем максимум
    return maxVal;
}

// 3. Максимум нижнетреугольной части (включая диагональ)
// Нижний треугольник: элементы, где номер строки >= номеру столбца (j <= i)
float maxLowerTriangular(float m[N][N])
{
    float maxVal = m[0][0];  // Инициализируем первым элементом (он принадлежит нижнему треугольнику)
    for(int i = 0; i < N; i++)
        for(int j = 0; j <= i; j++)  // Условие j <= i - элементы нижнего треугольника
            if(m[i][j] > maxVal)
                maxVal = m[i][j];
    return maxVal;
}

// 4. Максимум верхнетреугольной части (включая диагональ)
// Верхний треугольник: элементы, где номер строки <= номеру столбца (j >= i)
float maxUpperTriangular(float m[N][N])
{
    float maxVal = m[0][0];  // Инициализируем первым элементом (он принадлежит верхнему треугольнику)
    for(int i = 0; i < N; i++)
        for(int j = i; j < N; j++)  // Условие j >= i - элементы верхнего треугольника
            if(m[i][j] > maxVal)
                maxVal = m[i][j];
    return maxVal;
}

// 5. Минимум нижнетреугольной части
float minLowerTriangular(float m[N][N])
{
    float minVal = m[0][0];
    for(int i = 0; i < N; i++)
        for(int j = 0; j <= i; j++)  // Только нижний треугольник
            if(m[i][j] < minVal)
                minVal = m[i][j];
    return minVal;
}

// 6. Минимум верхнетреугольной части
float minUpperTriangular(float m[N][N])
{
    float minVal = m[0][0];
    for(int i = 0; i < N; i++)
        for(int j = i; j < N; j++)  // Только верхний треугольник
            if(m[i][j] < minVal)
                minVal = m[i][j];
    return minVal;
}

// 7. Минимум главной диагонали
// Главная диагональ: элементы, где i == j
float minMainDiagonal(float m[N][N])
{
    float minVal = m[0][0];  // Первый элемент главной диагонали
    for(int i = 1; i < N; i++)  // Начинаем с i=1, так как i=0 уже учтен
        if(m[i][i] < minVal)    // m[i][i] - элемент главной диагонали
            minVal = m[i][i];
    return minVal;
}

// 8. Максимум главной диагонали
float maxMainDiagonal(float m[N][N])
{
    float maxVal = m[0][0];
    for(int i = 1; i < N; i++)
        if(m[i][i] > maxVal)
            maxVal = m[i][i];
    return maxVal;
}

// 9. Минимум второстепенной диагонали
// Второстепенная диагональ: элементы, где j = N-1-i
float minSecondaryDiagonal(float m[N][N])
{
    float minVal = m[0][N-1];  // Первый элемент второстепенной диагонали (правый верхний угол)
    for(int i = 1; i < N; i++)
        if(m[i][N-1-i] < minVal)  // m[i][N-1-i] - элемент второстепенной диагонали
            minVal = m[i][N-1-i];
    return minVal;
}

// 10. Максимум второстепенной диагонали
float maxSecondaryDiagonal(float m[N][N])
{
    float maxVal = m[0][N-1];
    for(int i = 1; i < N; i++)
        if(m[i][N-1-i] > maxVal)
            maxVal = m[i][N-1-i];
    return maxVal;
}

// 11. Среднее арифметическое всей матрицы
float averageMatrix(float m[N][N])
{
    float sum = 0;  // Переменная для накопления суммы
    for(int i = 0; i < N; i++)
        for(int j = 0; j < N; j++)
            sum += m[i][j];  // Суммируем все элементы
    return sum / (N * N);    // Делим сумму на количество элементов (N*N)
}

// 12. Среднее арифметическое нижнетреугольной части
float averageLowerTriangular(float m[N][N])
{
    float sum = 0;
    int count = 0;  // Счетчик количества элементов в нижнем треугольнике
    for(int i = 0; i < N; i++)
        for(int j = 0; j <= i; j++)  // Только нижний треугольник
        {
            sum += m[i][j];  // Суммируем элементы
            count++;          // Увеличиваем счетчик
        }
    return sum / count;  // Среднее = сумма / количество
}

// 13. Среднее арифметическое верхнетреугольной части
float averageUpperTriangular(float m[N][N])
{
    float sum = 0;
    int count = 0;  // Счетчик для верхнего треугольника
    for(int i = 0; i < N; i++)
        for(int j = i; j < N; j++)  // Только верхний треугольник
        {
            sum += m[i][j];
            count++;
        }
    return sum / count;
}

// 14. Суммы строк
// Параметр sums[N] - массив для сохранения результатов
void sumRows(float m[N][N], float sums[N])
{
    for(int i = 0; i < N; i++)  // Для каждой строки
    {
        sums[i] = 0;  // Обнуляем сумму текущей строки
        for(int j = 0; j < N; j++)  // Проход по всем столбцам строки i
            sums[i] += m[i][j];      // Добавляем элемент к сумме строки
    }
}

// 15. Суммы столбцов
void sumColumns(float m[N][N], float sums[N])
{
    for(int j = 0; j < N; j++)  // Для каждого столбца
    {
        sums[j] = 0;  // Обнуляем сумму текущего столбца
        for(int i = 0; i < N; i++)  // Проход по всем строкам столбца j
            sums[j] += m[i][j];      // Добавляем элемент к сумме столбца
    }
}

// 16. Минимальные значения строк
void minRows(float m[N][N], float mins[N])
{
    for(int i = 0; i < N; i++)  // Для каждой строки
    {
        mins[i] = m[i][0];  // Предполагаем, что минимум - первый элемент строки
        for(int j = 1; j < N; j++)  // Начинаем с j=1, так как j=0 уже учтен
            if(m[i][j] < mins[i])    // Если нашли элемент меньше
                mins[i] = m[i][j];    // Обновляем минимум
    }
}

// 17. Минимальные значения столбцов
void minColumns(float m[N][N], float mins[N])
{
    for(int j = 0; j < N; j++)  // Для каждого столбца
    {
        mins[j] = m[0][j];  // Предполагаем, что минимум - первый элемент столбца
        for(int i = 1; i < N; i++)  // Начинаем с i=1
            if(m[i][j] < mins[j])    // Если нашли элемент меньше
                mins[j] = m[i][j];    // Обновляем минимум
    }
}

// 18. Максимальные значения строк
void maxRows(float m[N][N], float maxs[N])
{
    for(int i = 0; i < N; i++)  // Для каждой строки
    {
        maxs[i] = m[i][0];  // Предполагаем, что максимум - первый элемент строки
        for(int j = 1; j < N; j++)  // Начинаем с j=1
            if(m[i][j] > maxs[i])    // Если нашли элемент больше
                maxs[i] = m[i][j];    // Обновляем максимум
    }
}

// 19. Максимальные значения столбцов
void maxColumns(float m[N][N], float maxs[N])
{
    for(int j = 0; j < N; j++)  // Для каждого столбца
    {
        maxs[j] = m[0][j];  // Предполагаем, что максимум - первый элемент столбца
        for(int i = 1; i < N; i++)  // Начинаем с i=1
            if(m[i][j] > maxs[j])    // Если нашли элемент больше
                maxs[j] = m[i][j];    // Обновляем максимум
    }
}

// 20. Средние арифметические строк
void averageRows(float m[N][N], float avgs[N])
{
    for(int i = 0; i < N; i++)  // Для каждой строки
    {
        float sum = 0;  // Сумма элементов строки
        for(int j = 0; j < N; j++)  // Проход по всем столбцам
            sum += m[i][j];          // Суммируем элементы строки
        avgs[i] = sum / N;  // Среднее = сумма / количество элементов в строке (N)
    }
}

// 21. Средние арифметические столбцов
void averageColumns(float m[N][N], float avgs[N])
{
    for(int j = 0; j < N; j++)  // Для каждого столбца
    {
        float sum = 0;  // Сумма элементов столбца
        for(int i = 0; i < N; i++)  // Проход по всем строкам
            sum += m[i][j];          // Суммируем элементы столбца
        avgs[j] = sum / N;  // Среднее = сумма / количество элементов в столбце (N)
    }
}

// 22. Сумма нижнетреугольной части
float sumLowerTriangular(float m[N][N])
{
    float sum = 0;
    for(int i = 0; i < N; i++)
        for(int j = 0; j <= i; j++)  // Только нижний треугольник
            sum += m[i][j];
    return sum;
}

// 23. Сумма верхнетреугольной части
float sumUpperTriangular(float m[N][N])
{
    float sum = 0;
    for(int i = 0; i < N; i++)
        for(int j = i; j < N; j++)  // Только верхний треугольник
            sum += m[i][j];
    return sum;
}

// 24. Элемент, наиболее близкий к среднему арифметическому
// Параметры передаются по ссылке (&), чтобы вернуть несколько значений
void findClosestToAverage(float m[N][N], float &value, int &row, int &col)
{
    float avg = averageMatrix(m);  // Вычисляем среднее арифметическое всей матрицы
    float minDiff = abs(m[0][0] - avg);  // Инициализируем минимальную разницу первым элементом
    
    value = m[0][0];  // Предполагаем, что первый элемент - искомый
    row = 0;          // Его строка
    col = 0;          // Его столбец
    
    for(int i = 0; i < N; i++)  // Проход по всем элементам
        for(int j = 0; j < N; j++)
        {
            // Вычисляем абсолютную разницу между элементом и средним
            float diff = abs(m[i][j] - avg);  // abs - абсолютное значение (модуль)
            
            if(diff < minDiff)  // Если разница меньше текущей минимальной
            {
                minDiff = diff;  // Обновляем минимальную разницу
                value = m[i][j];  // Запоминаем значение элемента
                row = i;          // Запоминаем строку
                col = j;          // Запоминаем столбец
            }
        }
}