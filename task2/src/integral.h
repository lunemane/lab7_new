#ifndef INTEGRAL_H
#define INTEGRAL_H

double f(double x);
double integral_sequential(double a, double b, long n);
double integral_parallel(long threads, double a, double b, long n);

#endif
