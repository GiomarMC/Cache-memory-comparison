#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 10000

double A[MAX][MAX], x[MAX], y[MAX];

int main()
{
    int i, j;

    for (i = 0; i < MAX; i++)
    {
        x[i] = 1.0;
        for (j = 0; j < MAX; j++)
        {
            A[i][j] = (double)(i + j);
        }
    }

    // ================================
    // Primer par de bucles
    // ================================
    for (i = 0; i < MAX; i++)
        y[i] = 0.0;

    clock_t start1 = clock();

    for (i = 0; i < MAX; i++)
        for (j = 0; j < MAX; j++)
            y[i] += A[i][j] * x[j];

    clock_t end1 = clock();
    double time1 = (double)(end1 - start1) / CLOCKS_PER_SEC;

    printf("Tiempo primer par de bucles: %f seg\n", time1);

    // ================================
    // Segundo par de bucles
    // ================================
    for (i = 0; i < MAX; i++)
        y[i] = 0.0;

    clock_t start2 = clock();

    for (j = 0; j < MAX; j++)
        for (i = 0; i < MAX; i++)
            y[i] += A[i][j] * x[j];

    clock_t end2 = clock();
    double time2 = (double)(end2 - start2) / CLOCKS_PER_SEC;

    printf("Tiempo segundo par de bucles: %f seg\n", time2);

    return 0;
}