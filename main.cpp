#include <iostream>
#include <limits>
#include <windows.h>
#include <locale>

using namespace std;

const int MAX_SIZE = 50;

// Налаштування кирилиці в консолі Windows
void setupConsole()
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    setlocale(LC_ALL, ".UTF-8");
    system("chcp 65001 > nul");
}

// Очищення некоректного введення
void clearBadInput()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Введення цілого числа з перевіркою
int inputInt(const string& message, int minValue, int maxValue)
{
    int value;

    while (true)
    {
        cout << message;
        cin >> value;

        if (cin.fail() || value < minValue || value > maxValue)
        {
            clearBadInput();
            cout << "Помилка! Введіть ціле число від "
                 << minValue << " до " << maxValue << "." << endl;
        }
        else
        {
            return value;
        }
    }
}

// Введення матриці
void inputMatrix(int matrix[MAX_SIZE][MAX_SIZE], int rows, int cols)
{
    cout << "Введіть елементи матриці:" << endl;

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            while (true)
            {
                cout << "matrix[" << i + 1 << "][" << j + 1 << "] = ";
                cin >> matrix[i][j];

                if (cin.fail())
                {
                    clearBadInput();
                    cout << "Помилка! Введіть ціле число." << endl;
                }
                else
                {
                    break;
                }
            }
        }
    }
}

// Виведення матриці
void outputMatrix(int matrix[MAX_SIZE][MAX_SIZE], int rows, int cols)
{
    cout << endl << "Матриця:" << endl;

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            cout << matrix[i][j] << "\t";
        }

        cout << endl;
    }
}

// Matrix26: пошук стовпця з найменшим добутком елементів
void findColumnWithMinProduct(int matrix[MAX_SIZE][MAX_SIZE], int rows, int cols)
{
    long long minProduct = 1;
    int minColumn = 0;

    // Добуток елементів першого стовпця
    for (int i = 0; i < rows; i++)
    {
        minProduct *= matrix[i][0];
    }

    // Перевірка інших стовпців
    for (int j = 1; j < cols; j++)
    {
        long long product = 1;

        for (int i = 0; i < rows; i++)
        {
            product *= matrix[i][j];
        }

        if (product < minProduct)
        {
            minProduct = product;
            minColumn = j;
        }
    }

    cout << endl;
    cout << "Номер стовпця з найменшим добутком: " << minColumn + 1 << endl;
    cout << "Найменший добуток елементів стовпця: " << minProduct << endl;
}

// Matrix76: обнулення елементів нижче головної діагоналі
// Умовний оператор не використовується
void zeroElementsBelowMainDiagonal(int matrix[MAX_SIZE][MAX_SIZE], int size)
{
    for (int i = 1; i < size; i++)
    {
        for (int j = 0; j < i; j++)
        {
            matrix[i][j] = 0;
        }
    }
}

// Завдання 1 — Matrix26
void task1()
{
    int matrix[MAX_SIZE][MAX_SIZE];
    int rows, cols;

    cout << endl;
    cout << "Завдання 1. Matrix26" << endl;
    cout << "Знайти номер стовпця з найменшим добутком елементів." << endl;

    rows = inputInt("Введіть кількість рядків M від 2 до 50: ", 2, MAX_SIZE);
    cols = inputInt("Введіть кількість стовпців N від 2 до 50: ", 2, MAX_SIZE);

    inputMatrix(matrix, rows, cols);
    outputMatrix(matrix, rows, cols);

    findColumnWithMinProduct(matrix, rows, cols);
}

// Завдання 2 — Matrix76
void task2()
{
    int matrix[MAX_SIZE][MAX_SIZE];
    int size;

    cout << endl;
    cout << "Завдання 2. Matrix76" << endl;
    cout << "Обнулити елементи квадратної матриці нижче головної діагоналі." << endl;

    size = inputInt("Введіть порядок квадратної матриці M від 2 до 50: ", 2, MAX_SIZE);

    inputMatrix(matrix, size, size);

    cout << endl << "Початкова матриця:";
    outputMatrix(matrix, size, size);

    zeroElementsBelowMainDiagonal(matrix, size);

    cout << endl << "Матриця після перетворення:";
    outputMatrix(matrix, size, size);
}

// Головне меню
int main()
{
    setupConsole();

    int choice;

    do
    {
        cout << endl;
        cout << "===== Лабораторна робота №7 =====" << endl;
        cout << "Євчук В. В., група 319" << endl;
        cout << "1 - Виконати завдання Matrix26" << endl;
        cout << "2 - Виконати завдання Matrix76" << endl;
        cout << "0 - Вихід" << endl;

        choice = inputInt("Ваш вибір: ", 0, 2);

        switch (choice)
        {
        case 1:
            task1();
            break;

        case 2:
            task2();
            break;

        case 0:
            cout << "Завершення програми." << endl;
            break;
        }

    } while (choice != 0);

    return 0;
}