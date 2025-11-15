#include "integral.h"
#include <math.h>
#include <pthread.h>
#include <stdlib.h>
#include <stdio.h>

typedef struct {
    long start_idx;
    long end_idx;
    double a;
    double h;
    double partial;
} ThreadArg;

static pthread_mutex_t result_mutex = PTHREAD_MUTEX_INITIALIZER;
static double global_result = 0.0;

double f(double x) {
    return x * x;
}

void *thread_worker(void *arg) {
    ThreadArg *t = (ThreadArg*)arg;
    double local = 0.0;
    double a = t->a;
    double h = t->h;

    for (long i = t->start_idx; i < t->end_idx; i++) {
        double mid = a + (i + 0.5) * h;
        local += f(mid);
    }
    local *= h;

    pthread_mutex_lock(&result_mutex);
    global_result += local;
    pthread_mutex_unlock(&result_mutex);

    t->partial = local;
    return NULL;
}

double integral_sequential(double a, double b, long n) {
    double h = (b - a) / n;
    double s = 0;
    for (long i = 0; i < n; i++) {
        double mid = a + (i + 0.5) * h;
        s += f(mid);
    }
    return s * h;
}

double integral_parallel(long threads, double a, double b, long n) {
    pthread_t *tids = malloc(sizeof(pthread_t) * threads);
    ThreadArg *args = malloc(sizeof(ThreadArg) * threads);

    double h = (b - a) / n;
    global_result = 0;

    long base = n / threads;
    long rem  = n % threads;
    long idx  = 0;

    for (long i = 0; i < threads; i++) {
        long count = base + (i < rem ? 1 : 0);
        args[i].start_idx = idx;
        args[i].end_idx   = idx + count;
        args[i].a = a;
        args[i].h = h;
        idx += count;

        pthread_create(&tids[i], NULL, thread_worker, &args[i]);
    }

    for (long i = 0; i < threads; i++)
        pthread_join(tids[i], NULL);

    free(tids);
    free(args);

    return global_result;
}
