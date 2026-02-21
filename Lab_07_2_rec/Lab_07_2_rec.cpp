#include <iostream>
#include <iomanip>
#include <time.h>

using namespace std;

void CreateRow(int** a, const int rowNo, const int N, const int Low, const int High, int colNo)
{
    a[rowNo][colNo] = Low + rand() % (High - Low + 1);
    if (colNo < N - 1)
        CreateRow(a, rowNo, N, Low, High, colNo + 1);
}

void CreateRows(int** a, const int k, const int N, const int Low, const int High, int rowNo)
{
    CreateRow(a, rowNo, N, Low, High, 0);
    if (rowNo < k - 1)
        CreateRows(a, k, N, Low, High, rowNo + 1);
}

void PrintRow(int** a, const int rowNo, const int N, int colNo)
{
    cout << setw(4) << a[rowNo][colNo];
    if (colNo < N - 1)
        PrintRow(a, rowNo, N, colNo + 1);
    else
        cout << endl;
}

void PrintRows(int** a, const int k, const int N, int rowNo)
{
    PrintRow(a, rowNo, N, 0);
    if (rowNo < k - 1)
        PrintRows(a, k, N, rowNo + 1);
    else
        cout << endl;
}

// функція для пошуку максимуму в рядку
void FindMaxInRow(int** a, const int rowNo, const int N, int colNo, int& maxVal)
{
    if (a[rowNo][colNo] > maxVal)
        maxVal = a[rowNo][colNo];

    if (colNo < N - 1)
        FindMaxInRow(a, rowNo, N, colNo + 1, maxVal);
}

// функція для пошуку мінімального серед максимумів парних рядків
void SearchMinEvenRows(int** a, const int k, const int N, int rowNo, int& minEven, int& found)
{
    // rowNo має бути парним
    if (rowNo < k)
    {
        // Знаходимо максимум у поточному парному рядку
        int maxInRow = a[rowNo][0];
        FindMaxInRow(a, rowNo, N, 0, maxInRow);

        // Якщо це перший знайдений максимум або він менший за поточний мінімум
        if (found == 0)
        {
            minEven = maxInRow;
            found = 1;
        }
        else if (maxInRow < minEven)
        {
            minEven = maxInRow;
        }

        // Переходимо до наступного парного рядка (+2)
        SearchMinEvenRows(a, k, N, rowNo + 2, minEven, found);
    }
}

int main()
{
    srand((unsigned)time(NULL));

    int k, N;
    cout << "k = "; cin >> k;
    cout << "n = "; cin >> N;
    cout << endl;

    int** a = new int* [k];
    for (int i = 0; i < k; i++)
        a[i] = new int[N];

    int Low = -9, High = 25;
    CreateRows(a, k, N, Low, High, 0);

    PrintRows(a, k, N, 0);

    int minEven;
    int found = 0;

    // Починаємо з рядка 0 (перший парний рядок)
    SearchMinEvenRows(a, k, N, 0, minEven, found);

    if (found == 1)
    {
        cout << "min even = " << minEven << endl;
    }
    else
    {
        cout << "there are no even rows" << endl;
    }

    for (int i = 0; i < k; i++)
        delete[] a[i];
    delete[] a;

    return 0;
}