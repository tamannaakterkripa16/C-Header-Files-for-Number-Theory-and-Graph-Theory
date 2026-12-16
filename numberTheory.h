#ifndef NUMBER_THEORY_H
#define NUMBER_THEORY_H

#include <stdbool.h>

/* GCD: finds the greatest common divisor of a and b using the Euclidean
   algorithm (keep replacing the pair with (b, a % b) until b hits 0).
   a and b should both be between 0 and 10^18.
   Gives back the GCD, and 0 if both a and b are 0. */
long long GCD(long long a, long long b);

/* isPrime: tells you whether n is prime.
   n should be between 0 and 10^12.
   Gives back true if n is prime, and false if it isn't. Anything below 2
   (0, 1, or a negative number) is not prime, so it also gives false. */
bool isPrime(long long n);

/* nPr: counts the ways to arrange r items picked from n items, where the
   order matters.
   Both n and r are ints, and they should satisfy 0 <= r <= n <= 20.
   Gives back n!/(n-r)! for valid input, 0 if r is bigger than n, and -1 if
   n or r is negative or n is more than 20. */
long long nPr(int n, int r);

/* nCr: counts how many different groups of r items you can pick from n
   items, where the order doesn't matter.
   Both n and r are ints, and they should satisfy 0 <= r <= n <= 60.
   Gives back n!/(r!(n-r)!) for valid input, 0 if r is bigger than n, and -1
   if n or r is negative or n is more than 60. */
long long nCr(int n, int r);

#endif
