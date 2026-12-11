CC     = gcc
CFLAGS = -Wall -Wextra -std=c11 -g

.PHONY: all asan test clean

all: topologica

topologica: Grafo.o main.o
	$(CC) $(CFLAGS) -o topologica Grafo.o main.o

Grafo.o: Grafo.c Grafo.h
	$(CC) $(CFLAGS) -c Grafo.c

main.o: main.c Grafo.h
	$(CC) $(CFLAGS) -c main.c

# Versao com AddressSanitizer e UndefinedBehaviorSanitizer
asan: topologica_asan

topologica_asan: Grafo.c main.c Grafo.h
	$(CC) $(CFLAGS) -fsanitize=address,undefined -o topologica_asan Grafo.c main.c

# Roda o programa com cada arquivo de exemplos/
test: topologica
	@for f in exemplos/*.txt; do \
		echo "=== $$f"; \
		./topologica < $$f; \
		echo; \
	done

clean:
	rm -f *.o topologica topologica_asan
