#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include "integral.h"

static double now() {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec + t.tv_nsec * 1e-9;
}

int main(int argc, char **argv) {
    if (argc < 5) {
        printf("Usage: ./integral <threads> <a> <b> <epsilon>\n");
        return 1;
    }

    long threads = atol(argv[1]);
    double a = atof(argv[2]);
    double b = atof(argv[3]);
    double eps = atof(argv[4]);

    long N = 1024;
    double I1, I2;

    double start = now();
    int iter = 0;

    while (1) {
        I1 = integral_parallel(threads, a, b, N);
        I2 = integral_parallel(threads, a, b, N * 2);
        iter++;

        printf("[iter %d] N=%ld I1=%.12lf I2=%.12lf diff=%.12lf\n",
               iter, N, I1, I2, fabs(I2 - I1));

        if (fabs(I2 - I1) <= eps) {
            double end = now();
            printf("Result = %.12lf (N=%ld)\nTime: %.6lf s\n",
                   I2, N * 2, end - start);
            break;
        }

        N *= 2;
    }

    return 0;
}
