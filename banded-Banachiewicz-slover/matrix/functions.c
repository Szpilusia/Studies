#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "program.h"

int load_data(const char *filename, double ***A, double **b, int *n)
{
    FILE *file;
    int i, j;
    int counter = 0;
    double temp;
    int size;

    file = fopen(filename, "r");
    if (file == NULL)
    {
        printf("Error opening file.\n");
        return 1;
    }

    // scanning how many numbers are in the matrix
    while (fscanf(file, "%lf", &temp) == 1)
    {
        counter++;
    }

    if (counter < 2)
    {
        printf("Not enough data in file.\n");
        fclose(file);
        return 1;
    }

    // whether it is square at all and < than counter
    size = 1;
    while (size * size + size < counter)
    {
        size++;
    }

    if (size * size + size != counter)
    {
        printf("Invalid number of elements in file.\n");
        fclose(file);
        return 1;
    }

    *n = size;
    // reserving nxn space for matrix A
    *A = create_matrix(*n);
    if (*A == NULL)
    {
        printf("Out of memory for matrix A.\n");
        fclose(file);
        return 1;
    }

    // and for vector b
    *b = malloc((*n) * sizeof(double));
    if (*b == NULL)
    {
        printf("Out of memory for vector b.\n");
        free_matrix(*A, *n);
        fclose(file);
        return 1;
    }

    rewind(file);

    // entering specific data into arrays
    for (i = 0; i < *n; i++)
    {
        for (j = 0; j < *n; j++)
        {
            fscanf(file, "%lf", &(*A)[i][j]);
        }
    }

    for (i = 0; i < *n; i++)
    {
        fscanf(file, "%lf", &(*b)[i]);
    }

    fclose(file);
    return 0;
}

double **create_matrix(int n)
{
    int i, j;
    double **M;

    M = malloc(n * sizeof(double *));
    if (M == NULL)
    {
        printf("Error creating matrix.\n");
        return NULL;
    }

    for (i = 0; i < n; i++)
    {
        M[i] = (double *)malloc(n * sizeof(double));
        if (M[i] == NULL)
        {
            for (j = 0; j < i; j++)
            {
                free(M[j]);
            }
            free(M);
            return NULL;
        }
    }

    return M;
}

int free_matrix(double **M, int n)
{
    int i;
    if (M == NULL)
    {
        printf("Error freeing matrix.\n");
        return 1;
    }

    for (i = 0; i < n; i++)
    {
        free(M[i]);
    }
    free(M);
    return 0;
}

int bandwidth(double **A, int n, int *p)
{
    int i, j;
    int distance;
    double difference;

    *p = 0;

    // check if matrix is symmetric and positive definite
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < i; j++)
        {
            difference = fabs(A[i][j] - A[j][i]);
            if (difference > 0.000000001)
            {
                printf("Matrix is not symmetric!\n");
                printf("A[%d][%d] = %f differs from A[%d][%d] = %f.\n", i, j, A[i][j], j, i, A[j][i]);
                return 1;
            }

            // determining the bandwidth
            if (fabs(A[i][j]) > 0.000000001)
            {
                distance = i - j;
                if (distance > *p)
                {
                    *p = distance;
                }
            }
        }
    }
    return 0;
}

int banachiewicz_decomposition(double **A, double **L, int n, int p)
{
    int i, j, k;
    int start, end;
    double sum;
    double under_root;

    // fill everything with zeros
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            L[i][j] = 0.0;
        }
    }

    for (j = 0; j < n; j++)
    {
        sum = 0.0;

        start = j - p; // We go back only by p fields from the band (because further there are zeros).
        if (start < 0)
        {
            start = 0;
        }

        for (k = start; k < j; k++) // We sum the squares of elements in the current row j
        {
            sum = sum + (L[j][k] * L[j][k]);
        }

        under_root = A[j][j] - sum; // We calculate the value under the square root for the diagonal element L[j][j]
        if (under_root <= 0.000000001)
        {
            printf("Matrix is not positive definite (cannot compute square root at position [%d][%d]).\n", j, j);
            return 1;
        }

        L[j][j] = sqrt(under_root);

        end = j + p; // determining the lower boundary of the band
        if (end >= n)
        {
            end = n - 1;
        }

        for (i = j + 1; i <= end; i++)
        {
            sum = 0.0;

            start = i - p;
            if (start < 0)
            {
                start = 0;
            }

            // We sum the products of elements from row i and row j within the band
            for (k = start; k < j; k++)
            {
                sum = sum + (L[i][k] * L[j][k]);
            }

            L[i][j] = (A[i][j] - sum) / L[j][j];
        }
    }

    return 0;
}

int solve(double **L, double *b, double *x, int n, int p)
{
    int i, k;
    int start, end;
    double sum;
    double *y;

    // temporary auxiliary vector
    y = malloc(n * sizeof(double));
    if (y == NULL)
    {
        printf("Out of memory for auxiliary vector y.\n");
        return 1;
    }

    //(L * y = b) from top to bottom
    for (i = 0; i < n; i++)
    {
        sum = 0.0;
        start = i - p;
        if (start < 0)
        {
            start = 0;
        }

        for (k = start; k < i; k++)
        {
            sum = sum + (L[i][k] * y[k]);
        }

        // Calculation of y[i]
        y[i] = (b[i] - sum) / L[i][i];
    }

    //(L^T * x = y) from bottom to top
    for (i = n - 1; i >= 0; i--)
    {
        sum = 0.0;
        end = i + p;
        if (end >= n)
        {
            end = n - 1;
        }

        for (k = i + 1; k <= end; k++)
        {
            sum = sum + (L[k][i] * x[k]);
        }

        // Calculation of x[i]
        x[i] = (y[i] - sum) / L[i][i];
    }

    free(y);
    return 0;
}

// Printing matrix A to console
int matrix(double **M, int n)
{
    int i, j;
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            printf("%8.3f ", M[i][j]);
        }
        printf("\n");
    }
    printf("\n");

    return 0;
}

// Printing vector b to console
int vector(double *v, int n)
{
    int i;
    for (i = 0; i < n; i++)
    {
        printf("%f\n", v[i]);
    }
    printf("\n");

    return 0;
}

int save_results(const char *filename, double **A, double **L, double *b, double *x, int n, int p)
{
    FILE *file;
    int i, j;

    file = fopen(filename, "w");
    if (file == NULL)
    {
        printf("Error opening file for writing (%s).\n", filename);
        return 1;
    }

    fprintf(file, "---- Input data ----\n");
    fprintf(file, "Size: %dx%d, Half-bandwidth p = %d\n\n", n, n, p);

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            fprintf(file, "%8.2f", A[i][j]);
        }
        fprintf(file, "\n");
    }
    fprintf(file, "\n");

    fprintf(file, "---- Vector b ----\n");
    for (i = 0; i < n; i++)
    {
        fprintf(file, "%8.2f\n", b[i]);
    }
    fprintf(file, "\n");

    fprintf(file, "---- Triangular matrix L ----\n");
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            fprintf(file, "%8.2f", L[i][j]);
        }
        fprintf(file, "\n");
    }
    fprintf(file, "\n");

    fprintf(file, "---- System solution (vector x) ----\n");
    for (i = 0; i < n; i++)
    {
        fprintf(file, "%8.2f\n", x[i]);
    }
    fclose(file);
    printf("Results have been saved to file: %s\n", filename);
    return 0;
}