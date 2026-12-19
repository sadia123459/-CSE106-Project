#ifndef NUMBERTHEORY_H
#define NUMBERTHEORY_H

#include <stdbool.h>

// Returns the GCD of a and b (0 <= a, b <= 10^18).
// Returns -1 for invalid input.
long long GCD(long long a, long long b);

// Checks whether n is prime (0 <= n <= 10^12).
// Returns true for prime numbers, false otherwise.
bool isPrime(long long n);

// Returns permutations of r items from n (0 <= r <= n <= 20).
// Returns 0 if r > n, or -1 for other invalid inputs.
long long nPr(int n, int r);

// Returns combinations of r items from n (0 <= r <= n <= 60).
// Returns 0 if r > n, or -1 for other invalid inputs.
long long nCr(int n, int r);

#endif