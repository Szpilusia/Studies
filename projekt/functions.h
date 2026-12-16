#ifndef FUNCTIONS_H
#define FUNCTIONS_H

char **load_file(const char *file_name, int *lines);
int check_sorting(char **array, int n);
char **merge_arrays(char **arr1, int n1, char **arr2, int n2);
int free_array(char **array, int n);

#endif