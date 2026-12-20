#ifndef PROGRAM_H
#define PROGRAM_H

double **create_matrix(int n);
int free_matrix(double **M, int n);

int load_data(const char *filename, double ***A, double **b, int *n);
int bandwidth(double **A, int n, int *p);
int banachiewicz_decomposition(double **A, double **L, int n, int p);

int solve(double **L, double *b, double *x, int n, int p);

int save_results(const char *filename, double **A, double **L, double *b, double *x, int n, int p);

int matrix(double **M, int n);
int vector(double *v, int n);

#endif