#include "numberTheory.h"
#include<stdio.h>

#define GCD_MAX    1000000000000000000LL
#define PRIME_MAX  1000000000000LL

long long GCD(long long a, long long b)
{
    if (a < 0 || a > GCD_MAX || b > GCD_MAX)
        return -1;
    while (b != 0) {
        long long remainder = a % b;
        a = b;
        b = remainder;
    }
    return a;
}

bool isPrime(long long n)
{
    if (n < 2 || n > PRIME_MAX)
        return false;
    if (n < 4)
        return true;
    if (n % 2 == 0 || n % 3 == 0)
     return false;

    for (long long i = 5; i*i <= n; i+=6) {
        if (n % i == 0 || n % (i + 2)== 0)
            return false;
    }
    return true;
}

long long nPr(int n, int r)
{
    if (n < 0 || r < 0 || n > 20)
        return -1;
    if (r > n)
        return 0;

    long long result = 1;
    for (int i = 0; i < r; ++i) {
        result *= (n - i);
    }
    return result;
}

long long nCr(int n, int r)
{
    if (n < 0 || r < 0 || n > 60)
        return -1;
    if (r > n)
        return 0;

    if (r > n - r)
        r = n - r;

    long long result = 1;
    for (int i = 1; i <= r; i++) {
        result = result * (n - r + i) / i;
    }
    return result;
}
