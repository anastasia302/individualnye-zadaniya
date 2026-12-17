#include <vector>
#include <stdexcept>
using namespace std;

vector<vector<int>> createMatrix(int n, int m)
{
    if (n < 0 || m < 0) // Проверка корректности размеров
        throw invalid_argument("Недопустимый размер матрицы");

    if (n == 0 || m == 0) return {}; // Обработка пустой матрицы

    vector<vector<int>> a(n, vector<int>(m)); // Создание матрицы

    for (int i = 0; i < n; i++) // Перебор строк
        for (int j = 0; j < m; j++) // Перебор столбцов
            a[i][j] = (1LL * i * i + 1LL * j * j) % 13; // Заполнение по формуле

    return a; // Возвращение сформированной матрицы
}
#include <iostream>
#include <iomanip>
#include <string>

void printMatrix(const vector<vector<int>>& a)
{
    if (a.empty() || a[0].empty()) // Проверка на пустую матрицу
    {
        cout << "Матрица пустая" << endl;
        return;
    }

    int width = 0; // Максимальная ширина элемента

    for (const auto& row : a)
        for (int element : row)
        {
            int length = to_string(element).length(); // Количество символов числа
            if (length > width)
                width = length;
        }

    for (const auto& row : a) // Перебор строк матрицы
    {
        for (int element : row)
            cout << setw(width + 2) << element; // Выравнивание по столбцам
        cout << endl; // Переход на следующую строку
    }
}
void transposeMatrix(vector<vector<int>>& a)
{
    if (a.empty() || a[0].empty()) // Проверка на пустую матрицу
    {
        printMatrix(a);
        return;
    }

    size_t n = a.size(); // Количество строк
    size_t m = a[0].size(); // Количество столбцов

    vector<vector<int>> b(m, vector<int>(n)); // Вспомогательная матрица

    for (size_t i = 0; i < n; i++)
        for (size_t j = 0; j < m; j++)
            b[j][i] = a[i][j]; // Замена строк столбцами

    a.swap(b); // Замена исходной матрицы транспонированной
    printMatrix(a); // Вывод результата
}
#include <algorithm>

void sortRows(vector<vector<int>>& a)
{
    for (auto& row : a) // Перебор строк матрицы
        sort(row.begin(), row.end()); // Сортировка элементов строки по возрастанию

    printMatrix(a); // Вывод отсортированной матрицы
}
void removeZeroRows(vector<vector<int>>& a)
{
    a.erase(remove_if(a.begin(), a.end(), [](const vector<int>& row)
        {
            return all_of(row.begin(), row.end(), [](int element)
                {
                    return element == 0; // Проверка элемента на равенство нулю
                });
        }), a.end()); // Удаление строк, состоящих только из нулей

    printMatrix(a); // Вывод полученной матрицы
}
int main()
{
    setlocale(LC_ALL, "Russian"); // Установка русской локали
    int n = 5, m = 6; // Размеры исходной матрицы

    try
    {
        vector<vector<int>> a = createMatrix(n, m); // Формирование матрицы

        cout << "Исходная матрица:" << endl;
        printMatrix(a); // Вывод исходной матрицы

        cout << "\nТранспонированная матрица:" << endl;
        transposeMatrix(a); // Транспонирование матрицы

        cout << "\nМатрица после сортировки строк по возрастанию:" << endl;
        sortRows(a); // Сортировка строк

        cout << "\nМатрица после удаления нулевых строк:" << endl;
        removeZeroRows(a); // Удаление нулевых строк
    }
    catch (const exception& e) // Обработка исключений
    {
        cerr << "Ошибка: " << e.what() << endl;
        return 1;
    }

    return 0; // Успешное завершение программы
}
