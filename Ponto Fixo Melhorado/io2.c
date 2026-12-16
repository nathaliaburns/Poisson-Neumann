#include "io2.h"
#include "funcoes2.h"
#include <stdio.h>

int salvaGraficos(double U[N+1][N+1], double h, int n){
  int i, j;

  FILE *solucao = fopen("solucao.dat", "w");
  FILE *exata = fopen("exata.dat", "w");
  FILE *fonte = fopen("fonte.dat", "w");
  FILE *contorno = fopen("contorno.dat", "w");

  if(solucao == NULL || exata == NULL || fonte == NULL || contorno == NULL){
    printf("Erro ao criar arquivos dos graficos.\n");
    if(solucao) 
      fclose(solucao);
    if(exata)
      fclose(exata);
    if(fonte)
      fclose(fonte);
    if(contorno)
      fclose(contorno);
    return 0;
  }

  for(i = 0; i <= n; i++){
    double x = i * h;
    for(j = 0; j <= n; j++){
      double y = j * h;

      fprintf(solucao, "%.12f %.12f %.12e\n", x, y, U[i][j]);
      fprintf(exata, "%.12f %.12f %.12e\n", x, y, uexata(x,y));
      fprintf(fonte, "%.12f %.12f %.12e\n", x, y, f(x,y));
    }
    
    fprintf(solucao, "\n");
    fprintf(exata, "\n");
    fprintf(fonte, "\n");
  }

  for(j = 0; j <= n; j++){ //Fronteira esquerda
    double y = j * h;
    fprintf(contorno, "0 %.12f %.12e\n", y, gEsquerda(y));
  }
  
  fprintf(contorno, "\n\n");

  for(j = 0; j <= n; j++){ //Fronteira direita
    double y = j * h;
    fprintf(contorno, "1 %.12f %.12e\n", y, gDireita(y));
  }
  
  fprintf(contorno, "\n\n");

  for(i = 0; i <= n; i++){ //Fronteira inferior
    double x = i * h;
    fprintf(contorno, "%.12f 0 %.12e\n", x, gInferior(x));
  }
  
  fprintf(contorno, "\n\n");

  for(i = 0; i <= n; i++){ //Fronteira superior
    double x = i * h;
    fprintf(contorno, "%.12f 1 %.12e\n", x, gSuperior(x));
  }

  fprintf(contorno, "\n\n");

  fclose(solucao);
  fclose(exata);
  fclose(fonte);
  fclose(contorno);
  return 1;
}
