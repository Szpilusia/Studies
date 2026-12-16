# Power Series Function Approximation

A program written in C designed to calculate and compare the values of a function $y = f(x)$ computed in two ways: using a **power series expansion** and an **analytical formula** over a given interval $[a, b]$.

## Features

- Dividing a given interval $[a, b]$ into $n$ equal subintervals and calculating values at each partition point.
- Computing the power series sum with a specified precision $\varepsilon$ and a cap on the maximum number of summed terms $M$.
- Returning the number of used series terms and the algorithm's stopping condition via pointers.
- Comparing approximated results against the exact analytical value of the function.
- Displaying a formatted results table on screen and automatically saving it to a text file.

## How the Algorithm Works

The summation of series terms terminates once one of the three stopping conditions (`ws`) is met:
- **`1` (Precision):** The desired calculation precision $\varepsilon$ (`delta`) has been reached.
- **`2` (Term limit):** The maximum allowable number of terms $M$ has been reached.
- **`3` (Precision + Limit):** Both the desired precision $\varepsilon$ and the maximum term limit $M$ were reached simultaneously on the $M$-th term.
