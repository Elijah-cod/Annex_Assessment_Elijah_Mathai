#include <math.h>
#include <stdio.h>

long pthFactor(long n, long p) {
    long limit = (long) sqrtl((long double) n);
    long factors_seen = 0;
    long total_factors = 0;

    /* First pass:
       check every number from 1 up to sqrt(n).
       If a number divides n, then we found a factor. */
    for (long i = 1; i <= limit; ++i) {
        if (n % i != 0) {
            continue;
        }

        ++factors_seen;

        /* If this is the p-th factor in ascending order, return it. */
        if (factors_seen == p) {
            return i;
        }

        /* Usually factors come in pairs, like 2 and 5 for 10.
           A perfect square adds only one factor at the middle. */
        if (i == n / i) {
            total_factors += 1;
        } else {
            total_factors += 2;
        }
    }

    /* If p is bigger than the number of factors, the answer is 0. */
    if (p > total_factors) {
        return 0;
    }

    /* Example for n = 10:
       small factors: 1, 2
       large factors: 5, 10
       If we want the 3rd factor, that matches the 2nd small factor's pair. */
    long pair_position = total_factors - p + 1;
    long current_position = 0;

    for (long i = 1; i <= limit; ++i) {
        if (n % i != 0) {
            continue;
        }

        ++current_position;
        if (current_position == pair_position) {
            return n / i;
        }
    }

    return 0;
}