#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Grafo.h"

#define TAM_NOME 128

static void remove_quebra_linha(char* str) {
    size_t tam = strlen(str);
    while (tam > 0 && (str[tam - 1] == '\n' || str[tam - 1] == '\r')) {
        str[--tam] = '\0';
    }
}

int main(int argc, char* argv[]) {
    FILE* fp = stdin;
    int N, M, i, u, v, cont, c;
    int qtd_trancados = 0, tem_trancados = 0, qtd_ord = 0, qtd_sem_base = 0;
    int status = 0;
    char (*nomes)[TAM_NOME] = NULL;
    int* ordem = NULL;
    int* marcado = NULL;
    int* trancado = NULL;
    Grafo* gr = NULL;

    if (argc > 1) {
        fp = fopen(argv[1], "r");
        if (fp == NULL) {
            fprintf(stderr, "Erro: nao foi possivel abrir o arquivo '%s'.\n", argv[1]);
            return 1;
        }
    }

    if (fscanf(fp, "%d %d", &N, &M) != 2 || N <= 0 || M < 0) {
        fprintf(stderr, "Erro: cabecalho invalido (esperado N M com N > 0 e M >= 0).\n");
        if (fp != stdin) fclose(fp);
        return 1;
    }

    while ((c = fgetc(fp)) != '\n' && c != EOF);

    nomes = malloc(N * sizeof(*nomes));
    ordem = (int*) malloc(N * sizeof(int));
    marcado = (int*) calloc(N, sizeof(int));
    gr = cria_Grafo(N, N, 0);

    if (nomes == NULL || ordem == NULL || marcado == NULL || gr == NULL) {
        fprintf(stderr, "Erro: falha na alocacao de memoria.\n");
        status = 1;
        goto cleanup;
    }

    for (i = 0; i < N; i++) {
        if (fgets(nomes[i], TAM_NOME, fp) == NULL) {
            fprintf(stderr, "Erro: entrada incompleta ao ler o nome do vertice %d.\n", i);
            status = 1;
            goto cleanup;
        }
        remove_quebra_linha(nomes[i]);
    }

    for (i = 0; i < M; i++) {
        if (fscanf(fp, "%d %d", &u, &v) != 2) {
            fprintf(stderr, "Erro: entrada incompleta ao ler arestas (esperadas %d, lidas %d).\n", M, i);
            status = 1;
            goto cleanup;
        }
        if (!insereAresta(gr, u, v, 1, 0.0f)) {
            fprintf(stderr, "Erro: aresta invalida (%d -> %d) para grafo com %d vertices.\n", u, v, N);
            status = 1;
            goto cleanup;
        }
    }

    if (fscanf(fp, "%d", &qtd_trancados) == 1) {
        if (qtd_trancados < 0 || qtd_trancados > N) {
            fprintf(stderr, "Erro: quantidade de conteudos trancados invalida (%d).\n", qtd_trancados);
            status = 1;
            goto cleanup;
        }
        if (qtd_trancados > 0) {
            tem_trancados = 1;
            trancado = (int*) calloc(N, sizeof(int));
            if (trancado == NULL) {
                fprintf(stderr, "Erro: falha na alocacao de memoria.\n");
                status = 1;
                goto cleanup;
            }
            for (i = 0; i < qtd_trancados; i++) {
                if (fscanf(fp, "%d", &v) != 1 || v < 0 || v >= N) {
                    fprintf(stderr, "Erro: lista de conteudos trancados incompleta ou invalida.\n");
                    status = 1;
                    goto cleanup;
                }
                trancado[v] = 1;
            }
        }
    }

    if (tem_trancados) {
        if (ordenacaoTopologicaTrancados_Grafo(gr, trancado, ordem, &qtd_ord) == -1) {
            fprintf(stderr, "Erro: falha ao executar a ordenacao topologica com trancados.\n");
            status = 1;
            goto cleanup;
        }

        for (i = 0; i < qtd_ord; i++)
            marcado[ordem[i]] = 1;

        printf("Conteudos trancados (%d):\n", qtd_trancados);
        for (i = 0; i < N; i++) {
            if (trancado[i])
                printf("  [%d] %s\n", i, nomes[i]);
        }

        printf("\nDa para estudar (%d):\n", qtd_ord);
        if (qtd_ord == 0) {
            printf("  (nenhum)\n");
        } else {
            for (i = 0; i < qtd_ord; i++)
                printf("  %d. [%d] %s\n", i + 1, ordem[i], nomes[ordem[i]]);
        }

        for (i = 0; i < N; i++) {
            if (!trancado[i] && !marcado[i])
                qtd_sem_base++;
        }

        printf("\nSem base (%d):\n", qtd_sem_base);
        if (qtd_sem_base == 0) {
            printf("  (nenhum)\n");
        } else {
            for (i = 0; i < N; i++) {
                if (!trancado[i] && !marcado[i])
                    printf("  [%d] %s\n", i, nomes[i]);
            }
        }
    } else {
        cont = ordenacaoTopologica_Grafo(gr, ordem);
        if (cont == -1) {
            fprintf(stderr, "Erro: falha ao executar a ordenacao topologica.\n");
            status = 1;
            goto cleanup;
        }

        if (cont < N) {
            for (i = 0; i < cont; i++)
                marcado[ordem[i]] = 1;

            printf("Aviso: o grafo possui ciclo (ou laco). Nao existe ordenacao topologica completa.\n");

            printf("\nOrdenados antes do ciclo (%d):\n", cont);
            if (cont == 0) {
                printf("  (nenhum)\n");
            } else {
                for (i = 0; i < cont; i++)
                    printf("  %d. [%d] %s\n", i + 1, ordem[i], nomes[ordem[i]]);
            }

            printf("\nSobraram (%d):\n", N - cont);
            for (i = 0; i < N; i++) {
                if (!marcado[i])
                    printf("  [%d] %s\n", i, nomes[i]);
            }
        } else {
            printf("Ordem topologica dos conteudos:\n");
            for (i = 0; i < N; i++) {
                printf("%d. [%d] %s\n", i + 1, ordem[i], nomes[ordem[i]]);
            }
        }
    }

cleanup:
    free(trancado);
    free(marcado);
    free(nomes);
    free(ordem);
    libera_Grafo(gr);
    if (fp != stdin) fclose(fp);
    return status;
}