#ifndef GAUSS_H
#define GAUSS_H

#include <math.h> // for abs value
#include <stdbool.h>

void partialPivot(double M[4][5]);

void backSubstitute(double M[4][5], double x[4]);

int gauss(double mat[4][5], double x[4]);

#endif