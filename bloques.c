#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 1024
#define BS 128

double A[MAX][MAX], B[MAX][MAX], C[MAX][MAX];

int minimo(int a, int b)
{
    return (a < b) ? a : b;
}

int main()
{
    int N = 1024;
    int i, j, k, ii, jj, kk;

    for (i = 0; i < N; i++)
    {
        for (j = 0; j < N; j++)
        {
            A[i][j] = (double)(i + j);
            B[i][j] = (double)(i - j);
            C[i][j] = 0.0;
        }
    }

    clock_t start_classic = clock();
    for (i = 0; i < N; i++)
    {
        for (j = 0; j < N; j++)
        {
            for (k = 0; k < N; k++)
            {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
    clock_t end_classic = clock();
    double time_classic = (double)(end_classic - start_classic) / CLOCKS_PER_SEC;
    printf("Tiempo multiplicacion clasica: %f seg\n", time_classic);

    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++)
            C[i][j] = 0.0;

    clock_t start_block = clock();
    for (ii = 0; ii < N; ii += BS)
    {
        for (jj = 0; jj < N; jj += BS)
        {
            for (kk = 0; kk < N; kk += BS)
            {
                for (i = ii; i < minimo(ii + BS, N); i++)
                {
                    for (j = jj; j < minimo(jj + BS, N); j++)
                    {
                        for (k = kk; k < minimo(kk + BS, N); k++)
                        {
                            C[i][j] += A[i][k] * B[k][j];
                        }
                    }
                }
            }
        }
    }
    clock_t end_block = clock();
    double time_block = (double)(end_block - start_block) / CLOCKS_PER_SEC;
    printf("Tiempo multiplicacion por bloques: %f seg\n", time_block);

    return 0;
}