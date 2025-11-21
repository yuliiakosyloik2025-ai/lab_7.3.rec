#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <cmath>

using namespace std;

void CreateRow(int** a, int rowNo, int colCount, int Low, int High, int colNo)
{
    a[rowNo][colNo] = Low + rand() % (High - Low + 1);
    if (colNo < colCount - 1)
        CreateRow(a, rowNo, colCount, Low, High, colNo + 1);
}

void CreateRows(int** a, int rowCount, int colCount, int Low, int High, int rowNo)
{
    CreateRow(a, rowNo, colCount, Low, High, 0);
    if (rowNo < rowCount - 1)
        CreateRows(a, rowCount, colCount, Low, High, rowNo + 1);
}

void PrintRow(int** a, int rowNo, int colCount, int colNo)
{
    cout << setw(5) << a[rowNo][colNo];
    if (colNo < colCount - 1)
        PrintRow(a, rowNo, colCount, colNo + 1);
    else
        cout << endl;
}

void PrintRows(int** a, int rowCount, int colCount, int rowNo)
{
    PrintRow(a, rowNo, colCount, 0);
    if (rowNo < rowCount - 1)
        PrintRows(a, rowCount, colCount, rowNo + 1);
    else
        cout << endl;
}

// ---------------------- Обчислення середнього сусідів ------------------------

double AvgOfNeighbors(int** a, int n, int i, int j, int x = -1, int y = -1, int sum = 0, int count = 0)
{
    if (x == -1) x = i - 1; // початкова координата рядка
    if (y == -1) y = j - 1; // початкова координата стовпця

    if (x <= i + 1)
    {
        if (y <= j + 1)
        {
            if (x >= 0 && x < n && y >= 0 && y < n && !(x == i && y == j))
            {
                sum += a[x][y];
                count++;
            }
            return AvgOfNeighbors(a, n, i, j, x, y + 1, sum, count);
        }
        else
            return AvgOfNeighbors(a, n, i, j, x + 1, j - 1, sum, count);
    }
    return (double)sum / count;
}

// ---------------------- Формування згладженої матриці ------------------------

void Smooth(int** a, int** b, int n, int i = 0, int j = 0)
{
    if (i < n)
    {
        if (j < n)
        {
            b[i][j] = (int)round(AvgOfNeighbors(a, n, i, j));
            Smooth(a, b, n, i, j + 1);
        }
        else
            Smooth(a, b, n, i + 1, 0);
    }
}

// ---------------------- Сума модулів нижче головної діагоналі ------------------------

int SumBelowMainDiagonal(int** b, int n, int i = 1, int j = 0, int sum = 0)
{
    if (i < n)
    {
        if (j < i)
        {
            sum += abs(b[i][j]);
            return SumBelowMainDiagonal(b, n, i, j + 1, sum);
        }
        else
            return SumBelowMainDiagonal(b, n, i + 1, 0, sum);
    }
    return sum;
}

int main()
{
    srand((unsigned)time(NULL));

    int n;
    int Low = -10;
    int High = -1; // від’ємні числа
    cout << "n = ";
    cin >> n;

    int** a = new int*[n];
    int** b = new int*[n];

    for (int i = 0; i < n; i++)
    {
        a[i] = new int[n];
        b[i] = new int[n];
    }

    CreateRows(a, n, n, Low, High, 0);

    cout << "\nOriginal matrix A:\n";
    PrintRows(a, n, n, 0);

    Smooth(a, b, n);

    cout << "Smoothed matrix B:\n";
    PrintRows(b, n, n, 0);

    int sum = SumBelowMainDiagonal(b, n);
    cout << "Sum of |elements| below main diagonal = " << sum << endl;

    for (int i = 0; i < n; i++)
    {
        delete[] a[i];
        delete[] b[i];
    }
    delete[] a;
    delete[] b;

    return 0;
}
