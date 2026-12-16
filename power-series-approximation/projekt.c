
#include <stdio.h>
#include <math.h>

double f_series(double x, double delta, int M, int *term_count, int *stop_cond)
{
    double sum = 0.0;
    double term = x * x;
    int n = 0;
    int power = 4;

    while (n < M)
    {
        sum = sum + term;
        n++;

        if (fabs(term) < delta)
        {
            if (n == M)
                *stop_cond = 3;
            else
                *stop_cond = 1;
            *term_count = n;
            return sum;
        }

        term = (pow(-1, n) * pow(x, power)) / (2 * n + 1);
        power = power + 2;
    }

    *stop_cond = 2;
    *term_count = n;
    return sum;
}

int main()
{
    double a, b, delta;
    int z, M;

    printf("Enter the start of the interval a (domain [-1, 1]): ");
    if (scanf("%lf", &a) != 1)
    {
        printf("Error: 'a' must be a number!\n");
        return 1;
    };

    printf("Enter the end of the interval b (domain [-1, 1]): ");
    if (scanf("%lf", &b) != 1)
    {
        printf("Error: 'b' must be a number!\n");
        return 1;
    };

    printf("Enter the number of subintervals z: ");
    if (scanf("%d", &z) != 1)
    {
        printf("Error: 'z' must be a number!\n");
        return 1;
    };

    printf("Enter the accuracy delta (e.g. 0.0001): ");
    if (scanf("%lf", &delta) != 1)
    {
        printf("Error: 'delta' must be a number!\n");
        return 1;
    };

    printf("Enter the maximum number of series terms M used to calculate the sum: ");
    if (scanf("%d", &M) != 1)
    {
        printf("Error: 'M' must be a number!\n");
        return 1;
    };

    if (a < -1.0 || b > 1.0 || a > b || z <= 0 || delta <= 0.0 || M <= 0)
    {
        printf("\nInvalid input! The domain is [-1, 1], and z, delta, and M must be greater than 0.\n");
        return 1;
    }

    FILE *file = fopen("results.txt", "w");

    if (file == NULL)
    {
        perror("Oops error! Something is wrong with the file\n");
        return 1;
    }

    double step = (b - a) / z;

    printf("\n%15s | %15s | %15s | %14s | %14s\n", "x", "f_series(x)", "f_exact(x)", "term count", "stop condition");
    printf("---------------------------------------------------------------------------------------\n");

    fprintf(file, "%15s | %15s | %15s | %14s | %14s\n", "x", "f_series(x)", "f_exact(x)", "term count", "stop condition");
    fprintf(file, "---------------------------------------------------------------------------------------\n");

    for (int i = 0; i <= z; i++)
    {
        double x = a + i * step;
        int term_count = 0;
        int stop_cond = 0;

        double ff_series = f_series(x, delta, M, &term_count, &stop_cond); // x^2  -(x^4/3)  +(x^6/5) -.....
        double f_exact = x * atan(x);                                      // x * arctan(x)

        printf("%15f | %15f | %15f | %14d | %14d\n", x, ff_series, f_exact, term_count, stop_cond);

        fprintf(file, "%15f | %15f | %15f | %14d | %14d\n", x, ff_series, f_exact, term_count, stop_cond);
    }

    fclose(file);
    printf("\nResults have been successfully saved to the file.\n");

    return 0;
}
