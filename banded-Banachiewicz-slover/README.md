# Solving Banded Systems of Linear Equations (Banachiewicz Decomposition)

A program written in C designed to solve a system of linear algebraic equations of the form Ax = b, where A is a symmetric, positive definite banded matrix, using triangular factor decomposition (A = L \cdot L^T).

## Features

Reading the input matrix A and vector B of arbitrary size n \times n from a text file (`data.txt`) using dynamic memory allocation (`malloc`). Checking whether the number of elements in the file matches a valid square system. Verifying the symmetry of matrix A and automatically detecting its half bandwidth p. Performing the Banachiewicz decomposition into a lower triangular matrix L while verifying positive definiteness. Solving the system of equations using forward and backward substitution. Displaying the input data, matrix L, and solution vector x on screen, saving them automatically to an output text file (`results.txt`), and performing full memory cleanup.

## How the Algorithm Works

The program executes sequentially in five main steps, terminating early with an error message if any validation fails:

1. **Loading:** reads numbers from `data.txt`, calculates the system size n, dynamically allocates memory for matrix A and vector b, and loads the values.
2. **Symmetry & Bandwidth Check:** compares corresponding off diagonal elements to ensure A is symmetric and determines the half bandwidth p.
3. **Decomposition:** computes the lower triangular matrix L such that A = L \cdot L^T, operating only within the matrix band and checking that values under the square root remain positive.
4. **Solving:** solves L \cdot y = b from top to bottom using a temporary auxiliary vector y, and then solves L^T \cdot x = y from bottom to top to obtain vector x.
5. **Output & Cleanup:** prints the matrices and vectors to the console, writes the results to `results.txt`, and frees all dynamically allocated memory.
