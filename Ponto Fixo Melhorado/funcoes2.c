#include "funcoes2.h"
#include <math.h>

double f(double x, double y){
  (void)x;
  (void)y;
  return 0.0; //u_xx + u_yy = 0
}

double uexata(double x, double y){//solucao exata
  return exp(x)*sin(y);
}

double gEsquerda(double y){ 
  return -sin(y);
}

double gDireita(double y){
  return exp(1.0) * sin(y);
}

double gInferior(double x){
  return -exp(x); 
}

double gSuperior(double x){
  return exp(x) * cos(1.0);
}
