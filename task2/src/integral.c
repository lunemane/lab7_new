#include "integral.h"
#include <math.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdlib.h>
#include <stdio.h>

/* Семофор замість м’ютекса */
static sem_t sem;
static double global_result = 0.0;

typedef struct {
    long start;
    long end;
    double a;
    double h;
} ThreadArg;

double f(double x) {
    return x * x;
}

void *worker(void *arg) {
    ThreadArg *t = (ThreadArg*)arg;
    double local = 0.0;

    for (long i = t->start; i < t->end; i++) {
        double mid = t->a + (i + 0.5) * t->h;
        local += f(mid);
    }
    local *= t->h;

    /* --- критична секція через СЕМАФОР --- */
    sem_wait(&sem);
    global_result += local;
    sem_post(&sem);

    return NULL;
}

double integral_sequential(double a, double b, long n) {
    double h = (b - a) / n;
    double sum = 0;

    for (long i = 0; i < n; i++) {
        double mid = a + (i + 0.5) * h;
        sum += f(mid);
    }

    return sum * h;
}

double integral_parallel(long threads, double a, double b, long n) {

    pthread_t *ids = malloc(sizeof(pthread_t) * threads);
    ThreadArg *args = malloc(sizeof(ThreadArg) * threads);

    double h = (b - a) / n;
    global_result = 0;

    /* ініціалізуємо семафор */
    sem_init(&sem, 0, 1);

    long base = n / threads;
    long rem  = n % threads;
    long idx  = 0;

    for (long t = 0; t < threads; t++) {
        long cnt = base + (t < rem ? 1 : 0);

        args[t].start = idx;
        args[t].end   = idx + cnt;
        args[t].a     = a;
        args[t].h     = h;

        idx += cnt;

        pthread_create(&ids[t], NULL, worker, &args[t]);
    }

    for (long t = 0; t < threads; t++)
        pthread_join(ids[t], NULL);

    sem_destroy(&sem);
    free(ids);
    free(args);

    return global_result;
}
