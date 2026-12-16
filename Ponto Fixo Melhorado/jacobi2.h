#ifndef JACOBI_H
#define JACOBI_H

#include "config2.h"

void montaRhs(double rhs[N+1][N+1], int n, double h);
double compatibilidade(double rhs[N+1][N+1], int n);
int resolveJacobi(double u[N+1][N+1], double rhs[N+1][N+1], int n, double *erroFinal);
double calculaRMS(double u[N+1][N+1], int n, double h);

#endif
