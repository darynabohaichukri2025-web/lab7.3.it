#include <iostream>
#include <iomanip>
#include <time.h>
#include <windows.h>
#include "Header.h"
using namespace std;

void Create(int** a, const int rowCount, const int colCount, const int Low, const int High);
void Print(int** a, const int rowCount, const int colCount);

int CountColsWithZero(int** a, const int rowCount, const int colCount);
void FindRowWithLongestSeries(int** a, const int rowCount, const int colCount);

int main()
{
    SetConsoleOutputCP(1251);
    srand((unsigned)time(NULL));

    int Low = -17;
    int High = 15;
    int rowCount, colCount;

    cout << "rowCount = ";
    cin >> rowCount;
    cout << "colCount = ";
    cin >> colCount;

    int** a = new int* [rowCount];
    for (int i = 0; i < rowCount; i++)
        a[i] = new int[colCount];

    Create(a, rowCount, colCount, Low, High);
    Print(a, rowCount, colCount);

     int count = CountColsWithZero(a, rowCount, colCount);
    cout << "Кількість стовпців з хоча б одним нульовим елементом: " << count << endl;

    FindRowWithLongestSeries(a, rowCount, colCount);

    for (int i = 0; i < rowCount; i++)
        delete[] a[i];
    delete[] a;

    return 0;
}

void Create(int** a, const int rowCount, const int colCount, const int Low, const int High)
{
    for (int i = 0; i < rowCount; i++)
        for (int j = 0; j < colCount; j++)
            a[i][j] = Low + rand() % (High - Low + 1);
}

void Print(int** a, const int rowCount, const int colCount)
{
    cout << endl;
    for (int i = 0; i < rowCount; i++)
    {
        for (int j = 0; j < colCount; j++)
            cout << setw(4) << a[i][j];
        cout << endl;
    }
    cout << endl;
}

int CountColsWithZero(int** a, const int rowCount, const int colCount)
{
    int count = 0;

    for (int j = 0; j < colCount; j++) 
    {
        bool hasZero = false;
        for (int i = 0; i < rowCount; i++) 
        {
            if (a[i][j] == 0)
            {
                hasZero = true;
                break; 
            }
        }
        if (hasZero)
            count++;
    }

    return count;
}

void FindRowWithLongestSeries(int** a, const int rowCount, const int colCount)
{
    int maxSeriesLen = 1;
    int rowWithMaxSeries = 0;

    for (int i = 0; i < rowCount; i++)
    {
        int currentLen = 1;
        for (int j = 1; j < colCount; j++)
        {
            if (a[i][j] == a[i][j - 1])
                currentLen++;
            else
                currentLen = 1;

            if (currentLen > maxSeriesLen)
            {
                maxSeriesLen = currentLen;
                rowWithMaxSeries = i;
            }
        }
    }

    cout << "Рядок з найдовшою серією однакових елементів: " << rowWithMaxSeries
        << " (довжина серії = " << maxSeriesLen << ")" << endl;
}
