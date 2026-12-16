# Alphabetical String Array Merging

A program written in C designed to read two text files into dynamic string arrays, verify that each file is sorted alphabetically, and merge them into a single sorted output array.

## Features
Dynamically reading text files of arbitrary size into memory using `malloc` and `realloc`, splitting the content line by line into string arrays.
Returning the total number of loaded lines for each file via pointers.
Validating that the input strings in both arrays are sorted alphabetically (`strcoll`).
Merging two sorted string arrays into a single newly allocated, alphabetically ordered array.
Displaying the merged result on screen and automatically saving it to an output text file (`results.txt`), followed by full memory cleanup.

## How the Algorithm Works
The program executes sequentially in four main steps, terminating early with an error message if any validation fails:
**1 (Loading):** loading files, reads and adding into dynamically resized buffers.
**2 (Sorting Verification):** iterates through each array and compares adjacent strings with `strcoll`.
**3 (Merging):** uses two indices (`i`, `j`) to compare the current elements of both arrays with `strcoll`, copying the alphabetically smaller string into the result array until both input arrays are exhausted.
**4 (Output & Cleanup):** The merged lines are printed, written and all dynamically allocated memory is released via free array.
