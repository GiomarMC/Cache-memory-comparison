#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 1000

double A[MAX][MAX], B[MAX][MAX], C[MAX][MAX];

int main()
{
    int N = 1000;
    int i, j, k;

    for (i = 0; i < N; i++)
    {
        for (j = 0; j < N; j++)
        {
            A[i][j] = (double)(i + j);
            B[i][j] = (double)(i - j);
            C[i][j] = 0.0;
        }
    }

    clock_t start = clock();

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

    clock_t end = clock();
    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Tiempo de multiplicacion %dx%d: %f seg\n", N, N, time_taken);

    return 0;
}