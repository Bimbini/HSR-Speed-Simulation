#include "gauss.h"

void partialPivot(double M[4][5])
{
    int R = 4;
    int C = 5;
    int pivotRow = 0;
    int numC = C;

    for (int col = 0; col < numC && pivotRow < R; col++)
    {
        int maxRow = pivotRow;

        // Cari row dengan angka terbesar
        for (int j = pivotRow + 1; j < R; j++)
        {
            if (fabs(M[j][col]) > fabs(M[maxRow][col]))
            {
                maxRow = j;
            }
        }

        // Cek apakah kolom ini sudah 0 semua
        if (fabs(M[maxRow][col]) < 1e-9)
        {
            continue;
        }

        // Taruh paling atas
        if (maxRow != pivotRow)
        {
            for (int k = 0; k < C; k++)
            {
                // swap baris
                double tmp = M[pivotRow][k];
                M[pivotRow][k] = M[maxRow][k];
                M[maxRow][k] = tmp;
            }
        }

        // SATU-kan upper triangle
        double valP = M[pivotRow][col];
        for (int k = col; k < C; k++)
        {
            M[pivotRow][k] = M[pivotRow][k] / valP;
        }

        for (int j = pivotRow + 1; j < R; j++)
        {
            double f = M[j][col];
            if (fabs(f) > 1e-9)
            {
                // Kurangi full column agar semua jadi 0
                for (int k = col; k < C; k++)
                {
                    M[j][k] = M[j][k] - f * M[pivotRow][k];
                }
            }
        }
        pivotRow++;
    }
}

void backSubstitute(double M[4][5], double x[4])
{
    int R = 4;
    int C = 5;

    for (int i = 0; i < C - 1; i++)
    {
        x[i] = 0.0;
    }

    for (int i = R - 1; i >= 0; i--)
    {
        int pivotC = -1;
        for (int c = 0; c < C - 1; c++)
        {
            if (fabs(M[i][c]) > 1e-9)
            {
                pivotC = c;
                break;
            }
        }
        if (pivotC == -1) continue; // Skip zero row

        double sum = 0.0;
        for (int j = pivotC + 1; j < C - 1; j++)
        {
            sum += M[i][j] * x[j];
        }
        x[pivotC] = (M[i][C - 1] - sum) / M[i][pivotC];
    }
}

int gauss(double mat[4][5], double x[4])
{
    int R = 4;
    int C = 5;

    partialPivot(mat);

    // Cek baris valid, tidak semua 0 (zeRow)
    for (int r = 0; r < R; r++)
    {
        bool zeRow = true;
        for (int c = 0; c < C - 1; c++)
        {
            if (fabs(mat[r][c]) > 1e-9)
            {
                zeRow = false;
                break;
            }
        }
        if (zeRow && fabs(mat[r][C - 1]) > 1e-9)
        {
            return 0; // Solusi tidak ada!
        }
    }

    int count = 0;
    for (int r = 0; r < R; r++)
    {
        for (int c = 0; c < C - 1; c++)
        {
            if (fabs(mat[r][c]) > 1e-9)
            {
                count++;
                break;
            }
        }
    }

    // Ini solusi banyak sebab row < vars
    if (count < C - 1)
    {
        return -1; // Solusi banyak
    }

    // Ini kalo cuma 1 solusi nya
    backSubstitute(mat, x);
    return 1; // Solusi unik
}