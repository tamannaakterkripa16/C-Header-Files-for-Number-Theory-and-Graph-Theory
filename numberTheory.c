#include "numberTheory.h"
#include <stdio.h>

long long GCD(long long a, long long b)
{
    while (b != 0) {
        long long remainder = a % b;
        a = b;
        b = remainder;
    }
    return a;
}

bool isPrime(long long n)
{
    long long divisor;

    if (n < 2) {
        return false;
    }

    if (n == 2) {
        return true;
    }

    if (n % 2 == 0) {
        return false;
    }

    for (divisor = 3; divisor <= n / divisor; divisor += 2) {
        if (n % divisor == 0) {
            return false;
        }
    }

    return true;
}

long long nPr(int n, int r)
{
    long long result = 1;
    int i;

    if (n < 0 || r < 0 || n > 20) {
        return -1;
    }
    if (r > n) {
        return 0;
    }

    for (i = 0; i < r; ++i) {
        result *= (long long)(n - i);
    }

    return result;
}

long long nCr(int n, int r)
{
    long long result = 1;
    int i;

    if (n < 0 || r < 0 || n > 60) {
        return -1;
    }
    if (r > n) {
        return 0;
    }

    if (r > n - r) {
        r = n - r;
    }

    for (i = 1; i <= r; ++i) {
        /* For n <= 60, this multiplication remains within long long. */
        result = result * (long long)(n - r + i) / (long long)i;
    }

    return result;
}
