CC = gcc
CFLAGS = -std=c11 -O2 -Wall -Wextra
LDLIBS = -lm

OBJ = main2.o jacobi2.o funcoes2.o io2.o

MALHAS = 10 20 40 80 160
TOL = $(shell awk '$$2 == "TOL" {print $$3}' config2.h)

.PHONY: all run convergencia2 clean

all: jacobi2 ordem_convergencia2

ifneq ($(filter clean,$(MAKECMDGOALS)),)
.NOTPARALLEL:
endif

# Compilacao do programa principal
jacobi2: $(OBJ)
	@$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

# Compilacao dos arquivos objetos
%.o: %.c
	@$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

# Compilacao do programa de convergencia
ordem_convergencia2: ordem_convergencia2.o
	@$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

# Execucao para todas as malhas
run: ordem_convergencia2
	@set -e; \
	inicio=$$(date +%s); \
	$(RM) jacobineumann2.dat h_erro2.dat ordem_convergencia2.dat; \
	printf '\n ==== Método Ponto Fixo MELHORADO - Discretização Nodal ====\n'; \
	printf '\tCalculando Jacobi-Neumann Relaxado\n'; \
	printf '\t\tTolerância = %s\n' "$(TOL)"; \
	printf ' ===============================================================\n'; \
	for n in $(MALHAS); do \
		$(MAKE) -s --no-print-directory -B jacobi2 CPPFLAGS="$(CPPFLAGS) -DN=$$n"; \
		./jacobi2; \
	done; \
	./ordem_convergencia2; \
	total=$$(( $$(date +%s) - inicio )); \
	printf '\nTempo total de execução = %02d h %02d min %02d s\n' \
		$$((total / 3600)) $$((total / 60 % 60)) $$((total % 60))

# Calculo da ordem de convergencia
convergencia2: ordem_convergencia2
	@./ordem_convergencia2

# Limpeza
clean:
	@$(RM) jacobi2 ordem_convergencia2 *.o *.d *.dat *.png

# Dependencias automaticas
-include $(OBJ:.o=.d) ordem_convergencia2.d

