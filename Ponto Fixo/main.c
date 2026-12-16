#include "jacobi.h"
#include "io.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

int main(void){
  int n = N;
  double h = 1.0 / n;
  double u[N+1][N+1], rhs[N+1][N+1];

  clock_t inicio = clock();

  montaRhs(rhs, n, h);
  double compat = compatibilidade(rhs, n);

  printf("\nN = %d \t h = %.8e\n", n, h);
  printf("Soma ponderada do rhs = %.12e\n", compat);

  fflush(stdout);

  double erroMax;

  int iter = resolveJacobi(u, rhs, n, &erroMax);

  double rms = calculaRMS(u, n, h);

  //Calculo da diferenca media
  double somaDiferenca = 0.0;
  double totalNos = (n + 1.0) * (n + 1.0);

  for(int i = 0; i <= n; i++){
    for(int j = 0; j <= n; j++){
      double uexata = exp(i*h) * sin(j*h);

      somaDiferenca += u[i][j] - uexata;
    }
  }

  double diferencaMedia = somaDiferenca / totalNos;

  //Calculo do RMS descontando a diferenca media
  double somaErroQuadratico = 0.0;

  for(int i = 0; i <= n; i++){
    for(int j = 0; j <= n; j++){
      double uexata = exp(i*h) * sin(j*h);
      double erro = u[i][j] - uexata - diferencaMedia;

      somaErroQuadratico += erro * erro;
    }
  }

  double rmsCorrigido = sqrt(somaErroQuadratico / totalNos);

  printf("Ponto u[0][0] = %.12e\n", u[0][0]);
  printf("Erro iterativo = %.12e\n", erroMax);

  printf("\nRMS em todos os nos = %.12e\n", rms);
  printf("Diferenca media = %.12e\n", diferencaMedia);
  printf("RMS depois de descontar a diferenca media = %.12e\n", rmsCorrigido);

  printf("\nTempo de CPU = %.3f s\n",
         (double)(clock() - inicio) / CLOCKS_PER_SEC);

  if(erroMax > TOL){
    puts("Limite de iteracoes atingido.");
    return EXIT_FAILURE;
  }

  printf("O método de Jacobi convergiu em %d iterações.\n", iter);

  FILE *arquivo = fopen("jacobineumann.dat", "a");
  if(arquivo == NULL){
    perror("Erro ao abrir jacobineumann.dat");
    return EXIT_FAILURE;
  }

  if(fprintf(arquivo, "%d %.12e\n", n, rmsCorrigido) < 0){
    perror("Erro ao gravar em jacobineumann.dat");
    fclose(arquivo);
    return EXIT_FAILURE;
  }

  if(fclose(arquivo) != 0){
    perror("Erro ao fechar jacobineumann.dat");
    return EXIT_FAILURE;
  }

  puts(" ===============================================================");

  return salvaGraficos(u, h, n) ? EXIT_SUCCESS : EXIT_FAILURE;
}
