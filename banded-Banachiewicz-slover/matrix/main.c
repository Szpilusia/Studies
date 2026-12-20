#include <stdio.h>
#include <stdlib.h>
#include "program.h"

int main()
{
    int n; // size nxn
    int p; // band
    double **A = NULL;
    double **L = NULL;
    double *b = NULL;
    double *x = NULL;

    if (load_data("data.txt", &A, &b, &n) != 0)
    {
        return 1;
    }

    // Check symmetry and detect half-bandwidth p
    if (bandwidth(A, n, &p) != 0)
    {
        free_matrix(A, n);
        free(b);
        return 1;
    }

    // Allocation of matrix L
    L = create_matrix(n);
    if (L == NULL)
    {
        printf("Out of memory for matrix L.\n");
        free_matrix(A, n);
        free(b);
        return 1;
    }

    x = malloc(n * sizeof(double));
    if (x == NULL)
    {
        printf("Out of memory for vector x.\n");
        free_matrix(A, n);
        free_matrix(L, n);
        free(b);
        return 1;
    }

    // Decomposition A = L * L^T
    if (banachiewicz_decomposition(A, L, n, p) != 0)
    {
        free_matrix(A, n);
        free_matrix(L, n);
        free(b);
        free(x);
        return 1;
    }

    // Solve the system L * L^T * x = b
    if (solve(L, b, x, n, p) != 0)
    {
        free_matrix(A, n);
        free_matrix(L, n);
        free(b);
        free(x);
        return 1;
    }

    printf("---- Input data ----\n\n");
    printf("Size: %dx%d, Half-bandwidth p = %d\n\n", n, n, p);
    matrix(A, n);

    printf("----- Vector b ----\n\n");
    vector(b, n);

    printf("---- Triangular matrix L ----\n\n");
    matrix(L, n);

    printf("---- System solution ----\n\n");
    vector(x, n);

    save_results("results.txt", A, L, b, x, n, p);

    free_matrix(A, n);
    free_matrix(L, n);
    free(b);
    free(x);

    return 0;
}