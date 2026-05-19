#include <iostream>
#include <iomanip>
#include <ctime>

using namespace std;

void Create(int** p, const int rowCount, const int colCount, const int Low, const int High);
void Print(int** p, const int rowCount, const int colCount);
void Sort(int** p, const int rowCount, const int colCount);
void Change(int** p, const int col1, const int col2, const int rowCount);
void Calc(int** p, const int rowCount, const int colCount, int& S, int& k);

int main()
{
    srand((unsigned)time(NULL));

    const int Low = -21;
    const int High = 24;
    const int rowCount = 9;
    const int colCount = 6;

    int** P = new int* [rowCount];
    for (int i = 0; i < rowCount; i++)
        P[i] = new int[colCount];

    Create(P, rowCount, colCount, Low, High);
    cout << "Initial matrix:\n";
    Print(P, rowCount, colCount);

    Sort(P, rowCount, colCount);
    cout << "Sorted matrix:\n";
    Print(P, rowCount, colCount);

    int S = 0;
    int k = 0;
    Calc(P, rowCount, colCount, S, k);

    cout << "S = " << S << endl;
    cout << "k = " << k << endl;
    cout << "Matrix after replacing elements:\n";
    Print(P, rowCount, colCount);

    for (int i = 0; i < rowCount; i++)
        delete[] P[i];
    delete[] P;

    return 0;
}

void Create(int** p, const int rowCount, const int colCount, const int Low, const int High)
{
    for (int i = 0; i < rowCount; i++)
        for (int j = 0; j < colCount; j++)
            p[i][j] = Low + rand() % (High - Low + 1);
}

void Print(int** p, const int rowCount, const int colCount)
{
    cout << endl;
    for (int i = 0; i < rowCount; i++)
    {
        for (int j = 0; j < colCount; j++)
            cout << setw(5) << p[i][j];
        cout << endl;
    }
    cout << endl;
}

void Sort(int** p, const int rowCount, const int colCount)
{
    for (int j0 = 0; j0 < colCount - 1; j0++)
    {
        for (int j1 = 0; j1 < colCount - j0 - 1; j1++)
        {
            if (
                (p[0][j1] < p[0][j1 + 1]) ||

                (p[0][j1] == p[0][j1 + 1] && p[1][j1] < p[1][j1 + 1]) ||

                (p[0][j1] == p[0][j1 + 1] && p[1][j1] == p[1][j1 + 1] && p[2][j1] > p[2][j1 + 1])
                )
            {
                Change(p, j1, j1 + 1, rowCount);
            }
        }
    }
}

void Change(int** p, const int col1, const int col2, const int rowCount)
{
    int tmp;
    for (int i = 0; i < rowCount; i++)
    {
        tmp = p[i][col1];
        p[i][col1] = p[i][col2];
        p[i][col2] = tmp;
    }
}

void Calc(int** p, const int rowCount, const int colCount, int& S, int& k)
{
    S = 0;
    k = 0;
    for (int i = 0; i < rowCount; i++)
    {
        for (int j = 0; j < colCount; j++)
        {
            if (p[i][j] >= 0 && p[i][j] % 3 == 0)
            {
                S += p[i][j];
                k++;
                p[i][j] = 0;
            }
        }
    }
}