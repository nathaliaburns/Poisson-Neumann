CC = gcc
CFLAGS = -std=c11 -O2 -Wall -Wextra
LDLIBS = -lm

OBJ = main.o jacobi.o funcoes.o io.o

MALHAS = 10 20 40 80 160
TOL = $(shell awk '$$2 == "TOL" {print $$3}' config.h)

.PHONY: all run convergencia clean

all: jacobi ordem_convergencia

ifneq ($(filter clean,$(MAKECMDGOALS)),)
.NOTPARALLEL:
endif

# Compilacao do programa principal
jacobi: $(OBJ)
	@$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

# Compilacao dos arquivos objetos
%.o: %.c
	@$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

# Compilacao do programa de convergencia
ordem_convergencia: ordem_convergencia.o
	@$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

# Execucao para todas as malhas
run: ordem_convergencia
	@set -e; \
	inicio=$$(date +%s); \
	$(RM) jacobineumann.dat h_erro.dat ordem_convergencia.dat; \
	printf '\n ==== Método Ponto Fixo - Discretização Nodal ====\n'; \
	printf '\tCalculando Jacobi-Neumann Relaxado\n'; \
	printf '\t\tTolerância = %s\n' "$(TOL)"; \
	printf ' ===============================================================\n'; \
	for n in $(MALHAS); do \
		$(MAKE) -s --no-print-directory -B jacobi CPPFLAGS="$(CPPFLAGS) -DN=$$n"; \
		./jacobi; \
	done; \
	./ordem_convergencia; \
	total=$$(( $$(date +%s) - inicio )); \
	printf '\nTempo total de execução = %02d h %02d min %02d s\n' \
		$$((total / 3600)) $$((total / 60 % 60)) $$((total % 60))

# Calculo da ordem de convergencia
convergencia: ordem_convergencia
	@./ordem_convergencia

# Limpeza
clean:
	@$(RM) jacobi ordem_convergencia *.o *.d *.dat *.png

# Dependencias automaticas
-include $(OBJ:.o=.d) ordem_convergencia.d

