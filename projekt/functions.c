#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "functions.h"

char **load_file(const char *file_name, int *lines)
{

    // is it empty?
    if (file_name == NULL || lines == NULL)
    {
        return NULL;
    }

    FILE *file = fopen(file_name, "r");
    if (file == NULL)
    {
        return NULL;
    }

    int capacity = 512;
    int length = 0;
    int line_count = 0;

    char *buffer = malloc(512);
    if (buffer == NULL)
    {
        fclose(file);
        return NULL;
    }

    buffer[0] = '\0';

    // position of the last write (\0), how many characters left, which file
    while (fgets(buffer + length, capacity - length, file) != NULL)
    {
        for (length; buffer[length] != '\0'; length++)
        {
            if (buffer[length] == '\n')
            {
                line_count++;
            }
        }

        if (length + 1 >= capacity)
        {
            capacity += 512;
            char *temp = realloc(buffer, capacity);
            if (temp == NULL)
            {
                printf("Error during realloc \n");
                free(buffer);
                fclose(file);
                return NULL;
            }

            buffer = temp;
        }
    }

    fclose(file);

    if (length == 0)
    {
        free(buffer);
        *lines = 0;
        return NULL;
    }

    // counting the last line in the file (if it doesn't end with \n)
    if (buffer[length - 1] != '\n')
    {
        line_count++;
    }

    *lines = line_count;

    char **array = malloc(line_count * sizeof(char *));
    if (array == NULL)
    {
        free(buffer);
        return NULL;
    }

    // reading rows
    array[0] = buffer;
    int row = 1;

    for (int i = 0; i < length; i++)
    {
        if (buffer[i] == '\n')
        {
            buffer[i] = '\0'; // stopping only occurs at \0
            if (row < line_count)
            {
                array[row++] = &buffer[i + 1];
            }
        }
    }

    return array;
}

int check_sorting(char **array, int n)
{
    if (array == NULL || n <= 0)
    {
        printf("Error with the array or its elements");
        return 1;
    }

    // strcoll compares alphabetically
    //  < 0 means arr1 comes earlier in the alphabet
    for (int i = 0; i < (n - 1); i++)
    {
        if (strcoll(array[i], array[i + 1]) > 0)
        {
            printf("The texts are not sorted alphabetically\n");
            printf("Incorrect word '%s'\n", array[i + 1]);
            return 1;
        }
    }
    return 0;
}

char **merge_arrays(char **arr1, int n1, char **arr2, int n2)
{
    // reserving space for array 1 and array 2
    char **result = malloc((n1 + n2) * sizeof(char *));
    if (result == NULL)
    {
        return NULL;
    }

    int i = 0;
    int j = 0;
    int k = 0;

    while (i < n1 && j < n2)
    {
        //  > 0 means arr2 comes earlier in the alphabet
        if (strcoll(arr1[i], arr2[j]) <= 0)
        {
            result[k] = malloc((strlen(arr1[i]) + 1) * sizeof(char));
            if (result[k] == NULL)
            {
                free_array(result, k);
                return NULL;
            }
            strcpy(result[k], arr1[i]);

            i++;
            k++;
        }
        else
        {
            result[k] = malloc((strlen(arr2[j]) + 1) * sizeof(char));
            if (result[k] == NULL)
            {
                free_array(result, k);
                return NULL;
            }
            strcpy(result[k], arr2[j]);
            j++;
            k++;
        }
    }

    // in case arr2 runs out, continue with arr1
    while (i < n1)
    {
        result[k] = malloc((strlen(arr1[i]) + 1) * sizeof(char));
        if (result[k] == NULL)
        {
            free_array(result, k);
            return NULL;
        }
        strcpy(result[k], arr1[i]);

        i++;
        k++;
    }

    // in case arr1 runs out, continue with arr2
    while (j < n2)
    {
        result[k] = malloc((strlen(arr2[j]) + 1) * sizeof(char));
        if (result[k] == NULL)
        {
            free_array(result, k);
            return NULL;
        }
        strcpy(result[k], arr2[j]);

        j++;
        k++;
    }

    return result;
}

int free_array(char **array, int n)
{
    if (array == NULL)
    {
        printf("Something went wrong with loading the array\n");
        return 1;
    }

    for (int i = 0; i < n; i++)
    {
        free(array[i]);
    }

    free(array);

    return 0;
}
