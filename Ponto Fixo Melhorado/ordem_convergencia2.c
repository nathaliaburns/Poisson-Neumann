#include <stdio.h>
#include <math.h>

/*verifica se N eh uma potencia de 2
int potenciaDe2(int n){
    return n >= 2 && (n & (n - 1)) == 0;
}
*/
int malhaValida(int n){
    return n == 10 || n == 20 || n == 40 ||
           n == 80 || n == 160;
}
int main(){
  FILE *entrada = fopen("jacobineumann2.dat", "r");

  if(entrada == NULL){
    fprintf(stderr, "Erro ao abrir jacobineumann2.dat\n");
    return 1;
  }

  FILE *saida = fopen("h_erro2.dat", "w");

  if(saida == NULL){
    fprintf(stderr, "Erro ao criar h_erro2.dat\n");
    fclose(entrada);
    return 1;
  }

  FILE *tabela = fopen("ordem_convergencia2.dat", "w");

  if(tabela == NULL){
    fprintf(stderr, "Erro ao criar ordem_convergencia2.dat\n");
    fclose(entrada);
    fclose(saida);
    return 1;
  }

  int n;
  int nAnterior = 0;

  double h;
  double erro;
  double erroAnterior = 0.0;
  double ordem;

  int quantidade = 0;

  fprintf(tabela, "# N\t h\t Erro_RMS\t Ordem\n");

  printf("\nESTUDO DA ORDEM DE CONVERGENCIA\n\n");

  printf("%8s %18s %18s %12s\n", "N", "h", "Erro RMS", "Ordem");
  printf("------------------------------------------------------------\n");

    while(fscanf(entrada, "%d %lf", &n, &erro) == 2){

      /*Considera apenas potencias de 2
      if(!potenciaDe2(n)){
        continue;
      }
      */
      
      if(!malhaValida(n)){
        continue;
      }

      //Desconsidera erros invalidos
      if(erro <= 0.0 || !isfinite(erro)){
        continue;
      }

      //Verifica se as malhas estao em ordem crescente
      if(n <= nAnterior){
        fprintf(stderr, "Malha repetida ou fora de ordem: N = %d\n", n);
        continue;
      }

      h = 1.0 / (double)n;

      fprintf(saida, "%.12e %.12e\n", h, erro);

      if(nAnterior == 0){
        fprintf(tabela, "%d %.12e %.12e -\n", n, h, erro);
        printf("%8d %18.12e %18.12e %12s\n", n, h, erro, "-");
      }
      
      else{
        //Calculo da ordem de convergencia
        ordem = log(erroAnterior / erro) / log((double)n / (double)nAnterior);
        fprintf(tabela, "%d %.12e %.12e %.6f\n", n, h, erro, ordem);
        printf("%8d %18.12e %18.12e %12.6f\n", n, h, erro, ordem);
      }

      //Armazena os dados para a proxima comparacao
      nAnterior = n;
      erroAnterior = erro;

      quantidade++;
    }

  fclose(entrada);
  fclose(saida);
  fclose(tabela);

  if(quantidade < 2){
    fprintf(stderr, "\nMalhas insuficientes para calcular a ordem.\n");
    return 1;
  }

  printf("\nArquivos gerados com sucesso:\n");
  printf("  h_erro2.dat\n");
  printf("  ordem_convergencia2.dat\n");

  return 0;
}
