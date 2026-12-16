#include "jacobi2.h"
#include "funcoes2.h"
#include <math.h>

double jacobiNeumann(double U[N+1][N+1], double rhs[N+1][N+1], int n, int i, int j){
  if(i > 0 && i < n && j > 0 && j < n){ //interior
    return 0.25 * (U[i + 1][j] + U[i - 1][j] + U[i][j + 1] + U[i][j - 1] + rhs[i][j]);
  }

  if(i == 0 && j > 0 && j < n){ //borda esquerda
    return 0.25 * (2 * U[1][j] + U[0][j + 1] + U[0][j - 1] + rhs[0][j]);
  }

   if(i == n && j > 0 && j < n){ //borda direita
    return 0.25 * (2 * U[n - 1][j] + U[n][j + 1] + U[n][j - 1] + rhs[n][j]);
  }

  if(j == 0 && i > 0 && i < n){ //borda inferior
    return 0.25 * (U[i + 1][0] + U[i - 1][0] + 2 * U[i][1] + rhs[i][0]);
  }

  if(j == n && i > 0 && i < n){ //borda superior
    return  0.25 * (U[i+1][n] + U[i - 1][n] + 2 * U[i][n - 1] + rhs[i][n]);
  }

  if(i == 0 && j == 0){ //canto inferior esquerdo
    return 0.25 * (2 * U[1][0] + 2* U[0][1] + rhs[0][0]);
  }

  if(i == n && j == 0){ //canto inferior direito x=1 y=0
    return 0.25 * (2 * U[n - 1][0] + 2* U[n][1] + rhs[n][0]);
  }

  if(i == 0 && j == n){ //canto superior esquerdo x=0 y=1
    return 0.25 * (2 * U[1][n] + 2* U[0][n - 1] + rhs[0][n]);
  }

  //canto superior direito x=1 y=1
  return 0.25 * (2 * U[n - 1][n] + 2* U[n][n - 1] + rhs[n][n]);
}


double peso(int i, int j, int n){
  int bordas = 0;

  if(i == 0 || i == n)
    bordas++;

  if(j == 0 || j == n)
    bordas++;

  if(bordas == 0)
    return 1;

  if(bordas == 1)
    return 0.5;

  return 0.25;
}

//monta o lado direito do sistema
void montaRhs(double rhs[N+1][N+1], int n, double h){
  for(int i = 0; i <= n; i++){
    for(int j = 0; j <= n; j++){
      rhs[i][j] = h*h*f(i*h, j*h);
    }
  }
  
  //percorre pela borda
  for(int k = 0; k <= n; k++){
    double s = k*h;
    rhs[0][k] += 2*h*gEsquerda(s); //sobe pela esquerda
    rhs[n][k] += 2*h*gDireita(s); //sobe pela direita
    rhs[k][0] += 2*h*gInferior(s); //esquerda -> direita pela borda inferior
    rhs[k][n] += 2*h*gSuperior(s); //esquerda -> direita pela borda superior
  }
}

//compatibilidade discreta, antes de fixar o canto.
double compatibilidade(double rhs[N+1][N+1], int n){
  double compat = 0.0;
  for(int i = 0; i <= n; i++){
    for(int j = 0; j <= n; j++){
      compat += peso(i, j, n)*rhs[i][j];
    }
  }
  return compat;
}

int resolveJacobi(double u[N+1][N+1], double rhs[N+1][N+1], int n, double *erroFinal){
  double uNovo[N+1][N+1];
  double erroMax;
  int iter = 0;
 
  do{
    erroMax = 0.0;
    for(int i = 0; i <= n; i++){
      for(int j = 0; j <= n; j++){
      
        if(i == 0 && j == 0){
          uNovo[0][0] = 0.0;
        } 
        
        else{
          double valor = jacobiNeumann(u, rhs, n, i, j);
          uNovo[i][j] = (1.0 - RELAXA)*u[i][j] + RELAXA*valor;
        }
        
        double erro = fabs(uNovo[i][j] - u[i][j]);
        if(erro > erroMax)
          erroMax = erro;
      }
    }
    for(int i = 0; i <= n; i++){
      for(int j = 0; j <= n; j++){
        u[i][j] = uNovo[i][j];
      }
    }
    
    iter++;
    
  } while(erroMax > TOL && iter < MAX_ITER);
  
  *erroFinal = erroMax;
  return iter;
}

//compara a solução numérica com a solução exata
double calculaRMS(double u[N+1][N+1], int n, double h){
  double somaErro = 0.0;
  for(int i = 0; i <= n; i++){
    for(int j = 0; j <= n; j++){
      double dif = u[i][j] - uexata(i*h, j*h);
      somaErro += dif*dif; //para que erros positivos e negativos não se cancelem
    }
  }
  
  return sqrt(somaErro / ((double)(n+1)*(n+1)));
}
