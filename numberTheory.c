#include "numberTheory.h"

// Greatest Common Divisor using Euclidean algorithm
long long GCD(long long a, long long b)
{
    if (a < 0 || b < 0 ||
        a > 1000000000000000000LL ||
        b > 1000000000000000000LL)
        return -1;

    while (b != 0)
    {
        long long temp = b;
        b = a % b;
        a = temp;
    }

    return a;
}

// Prime number checking
bool isPrime(long long n)
{
    if (n < 2 || n > 1000000000000LL)
        return false;

    if (n == 2)
        return true;

    if (n % 2 == 0)
        return false;

    for (long long i = 3; i <= n / i; i += 2)
    {
        if (n % i == 0)
            return false;
    }

    return true;
}

// Permutation
long long nPr(int n, int r)
{
    if (n < 0 || r < 0 || n > 20)
        return -1;

    if (r > n)
        return 0;

    long long result = 1;

    for (int i = 0; i < r; i++)
    {
        result *= (n - i);
    }

    return result;
}

// Combination
long long nCr(int n, int r)
{
    if (n < 0 || r < 0 || n > 60)
        return -1;

    if (r > n)
        return 0;

    if (r > n - r)
        r = n - r;

    long long result = 1;

    for (int i = 1; i <= r; i++)
    {
        result = result * (n - i + 1) / i;
    }

    return result;
}