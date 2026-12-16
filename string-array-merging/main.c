#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include "functions.h"

int main()
{
    setlocale(LC_ALL, "pl_PL.UTF-8");
    int n1 = 0;
    int n2 = 0;

    char **array_1 = load_file("array1.txt", &n1);
    if (array_1 == NULL)
    {
        printf("Error loading array 1\n");
        return 1;
    }

    char **array_2 = load_file("array2.txt", &n2);
    if (array_2 == NULL)
    {
        free_array(array_1, n1);
        printf("Error loading array 2\n");
        return 1;
    }

    int sorting1 = check_sorting(array_1, n1);
    if (sorting1 != 0)
    {
        printf("Error sorting array 1\n");
        free_array(array_1, n1);
        free_array(array_2, n2);
        return 1;
    }

    int sorting2 = check_sorting(array_2, n2);
    if (sorting2 != 0)
    {
        printf("Error sorting array 2\n");
        free_array(array_1, n1);
        free_array(array_2, n2);
        return 1;
    }

    char **result = merge_arrays(array_1, n1, array_2, n2);
    if (result == NULL)
    {
        printf("Error with the result\n");
        free_array(array_1, n1);
        free_array(array_2, n2);
        free_array(result, (n1 + n2));
        return 1;
    }

    FILE *results_file = fopen("results.txt", "w");
    if (results_file == NULL)
    {
        return 1;
    }

    for (int i = 0; i < (n1 + n2); i++)
    {
        printf("%s\n", result[i]);
        fprintf(results_file, "%s\n", result[i]);
    }

    fclose(results_file);
    free_array(array_1, n1);
    free_array(array_2, n2);
    free_array(result, (n1 + n2));
    return 0;
}