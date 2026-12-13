#include <stdio.h>
#include <stdlib.h>
#include "Grafo.h"

struct grafo {
    int eh_ponderado;
    int nro_vert;
    int grau_max;
    int **arestas;
    float **pesos;
    int *grau;
};

Grafo* cria_Grafo(int nro_vert, int grau_max, int eh_ponderado) {
    Grafo *gr;
    int v;
    if (nro_vert <= 0 || grau_max <= 0)
        return NULL;
    gr = (Grafo*) malloc(sizeof(struct grafo));
    if (gr == NULL)
        return NULL;
    gr->nro_vert = nro_vert;
    gr->grau_max = grau_max;
    gr->eh_ponderado = (eh_ponderado != 0) ? 1 : 0;
    gr->arestas = NULL;
    gr->pesos = NULL;

    gr->grau = (int*) calloc(nro_vert, sizeof(int));
    if (gr->grau == NULL) {
        free(gr);
        return NULL;
    }

    gr->arestas = (int**) calloc(nro_vert, sizeof(int*));
    if (gr->arestas == NULL) {
        libera_Grafo(gr);
        return NULL;
    }
    for (v = 0; v < nro_vert; v++) {
        gr->arestas[v] = (int*) malloc(grau_max * sizeof(int));
        if (gr->arestas[v] == NULL) {
            libera_Grafo(gr);
            return NULL;
        }
    }

    if (gr->eh_ponderado) {
        gr->pesos = (float**) calloc(nro_vert, sizeof(float*));
        if (gr->pesos == NULL) {
            libera_Grafo(gr);
            return NULL;
        }
        for (v = 0; v < nro_vert; v++) {
            gr->pesos[v] = (float*) malloc(grau_max * sizeof(float));
            if (gr->pesos[v] == NULL) {
                libera_Grafo(gr);
                return NULL;
            }
        }
    }
    return gr;
}

void libera_Grafo(Grafo* gr) {
    int v;
    if (gr == NULL)
        return;
    if (gr->arestas != NULL) {
        for (v = 0; v < gr->nro_vert; v++)
            free(gr->arestas[v]);
        free(gr->arestas);
    }
    if (gr->pesos != NULL) {
        for (v = 0; v < gr->nro_vert; v++)
            free(gr->pesos[v]);
        free(gr->pesos);
    }
    free(gr->grau);
    free(gr);
}

int insereAresta(Grafo* gr, int orig, int dest, int eh_digrafo, float peso) {
    if (gr == NULL)
        return 0;
    if (orig < 0 || orig >= gr->nro_vert)
        return 0;
    if (dest < 0 || dest >= gr->nro_vert)
        return 0;
    if (gr->grau[orig] == gr->grau_max)
        return 0;
    gr->arestas[orig][gr->grau[orig]] = dest;
    if (gr->eh_ponderado)
        gr->pesos[orig][gr->grau[orig]] = peso;
    gr->grau[orig]++;

    if (eh_digrafo == 0)
        insereAresta(gr, dest, orig, 1, peso);
    return 1;
}

int removeAresta(Grafo* gr, int orig, int dest, int eh_digrafo) {
    int i = 0;
    if (gr == NULL)
        return 0;
    if (orig < 0 || orig >= gr->nro_vert)
        return 0;
    if (dest < 0 || dest >= gr->nro_vert)
        return 0;

    while (i < gr->grau[orig] && gr->arestas[orig][i] != dest)
        i++;
    if (i == gr->grau[orig])
        return 0;

    gr->grau[orig]--;
    gr->arestas[orig][i] = gr->arestas[orig][gr->grau[orig]];
    if (gr->eh_ponderado)
        gr->pesos[orig][i] = gr->pesos[orig][gr->grau[orig]];

    if (eh_digrafo == 0)
        removeAresta(gr, dest, orig, 1);
    return 1;
}

void imprime_Grafo(Grafo* gr) {
    int v, i;
    if (gr == NULL)
        return;
    for (v = 0; v < gr->nro_vert; v++) {
        printf("  %d (grau %d):", v, gr->grau[v]);
        for (i = 0; i < gr->grau[v]; i++) {
            if (gr->eh_ponderado)
                printf(" %d(%.1f)", gr->arestas[v][i], gr->pesos[v][i]);
            else
                printf(" %d", gr->arestas[v][i]);
        }
        printf("\n");
    }
}

static void visita(Grafo* gr, int u, int* visitado, int* ordem, int* cont) {
    int i, w;
    visitado[u] = 1;
    ordem[*cont] = u;
    (*cont)++;
    for (i = 0; i < gr->grau[u]; i++) {
        w = gr->arestas[u][i];
        if (!visitado[w])
            visita(gr, w, visitado, ordem, cont);
    }
}

int buscaProfundidade_Grafo(Grafo* gr, int ini, int* ordem) {
    int *visitado, cont = 0;
    if (gr == NULL || ini < 0 || ini >= gr->nro_vert)
        return -1;
    visitado = (int*) calloc(gr->nro_vert, sizeof(int));
    if (visitado == NULL)
        return -1;
    visita(gr, ini, visitado, ordem, &cont);
    free(visitado);
    return cont;
}

int buscaProfundidadeIterativa_Grafo(Grafo* gr, int ini, int* ordem) {
    int *visitado, *pilha;
    int topo = 0, cont = 0, cap, u, i, w;
    if (gr == NULL || ini < 0 || ini >= gr->nro_vert)
        return -1;
    visitado = (int*) calloc(gr->nro_vert, sizeof(int));
    cap = gr->nro_vert * gr->grau_max + 1;
    pilha = (int*) malloc(cap * sizeof(int));
    if (visitado == NULL || pilha == NULL) {
        free(visitado);
        free(pilha);
        return -1;
    }
    pilha[topo++] = ini;
    while (topo > 0) {
        u = pilha[--topo];
        if (visitado[u])
            continue;
        visitado[u] = 1;
        ordem[cont++] = u;
        for (i = gr->grau[u] - 1; i >= 0; i--) {
            w = gr->arestas[u][i];
            if (!visitado[w])
                pilha[topo++] = w;
        }
    }
    free(pilha);
    free(visitado);
    return cont;
}

int buscaLargura_Grafo(Grafo* gr, int ini, int* ordem, int* dist, int* ant) {
    int *visitado, *fila;
    int inicio = 0, final = 0, cont = 0, u, i, w, v;
    if (gr == NULL || ini < 0 || ini >= gr->nro_vert)
        return -1;
    visitado = (int*) calloc(gr->nro_vert, sizeof(int));
    fila = (int*) malloc(gr->nro_vert * sizeof(int));
    if (visitado == NULL || fila == NULL) {
        free(visitado);
        free(fila);
        return -1;
    }
    for (v = 0; v < gr->nro_vert; v++) {
        dist[v] = -1;
        ant[v] = -1;
    }
    visitado[ini] = 1;
    dist[ini] = 0;
    fila[final++] = ini;
    while (inicio < final) {
        u = fila[inicio++];
        ordem[cont++] = u;
        for (i = 0; i < gr->grau[u]; i++) {
            w = gr->arestas[u][i];
            if (!visitado[w]) {
                visitado[w] = 1;
                dist[w] = dist[u] + 1;
                ant[w] = u;
                fila[final++] = w;
            }
        }
    }
    free(fila);
    free(visitado);
    return cont;
}

void imprimeCaminho(int* ant, int v) {
    if (ant[v] != -1) {
        imprimeCaminho(ant, ant[v]);
        printf(" -> ");
    }
    printf("%d", v);
}

int ordenacaoTopologica_Grafo(Grafo* gr, int* ordem) {
    int *grau_ent, *fila;
    int inicio = 0, final = 0, cont = 0, u, i, w, v;

    if (gr == NULL || ordem == NULL)
        return -1;

    grau_ent = (int*) calloc(gr->nro_vert, sizeof(int));
    fila = (int*) malloc(gr->nro_vert * sizeof(int));
    if (grau_ent == NULL || fila == NULL) {
        free(grau_ent);
        free(fila);
        return -1;
    }

    for (u = 0; u < gr->nro_vert; u++) {
        for (i = 0; i < gr->grau[u]; i++) {
            w = gr->arestas[u][i];
            grau_ent[w]++;
        }
    }

    for (v = 0; v < gr->nro_vert; v++) {
        if (grau_ent[v] == 0)
            fila[final++] = v;
    }

    while (inicio < final) {
        u = fila[inicio++];
        ordem[cont++] = u;
        for (i = 0; i < gr->grau[u]; i++) {
            w = gr->arestas[u][i];
            grau_ent[w]--;
            if (grau_ent[w] == 0)
                fila[final++] = w;
        }
    }

    free(fila);
    free(grau_ent);
    return cont;
}

int ordenacaoTopologicaTrancados_Grafo(Grafo* gr, const int* trancado, int* ordem, int* qtd_ordenados) {
    int *grau_ent, *fila;
    int inicio = 0, final = 0, cont = 0, u, i, w, v;

    if (gr == NULL || trancado == NULL || ordem == NULL || qtd_ordenados == NULL)
        return -1;

    grau_ent = (int*) calloc(gr->nro_vert, sizeof(int));
    fila = (int*) malloc(gr->nro_vert * sizeof(int));
    if (grau_ent == NULL || fila == NULL) {
        free(grau_ent);
        free(fila);
        return -1;
    }

    for (u = 0; u < gr->nro_vert; u++) {
        for (i = 0; i < gr->grau[u]; i++) {
            w = gr->arestas[u][i];
            grau_ent[w]++;
        }
    }

    for (v = 0; v < gr->nro_vert; v++) {
        if (grau_ent[v] == 0 && !trancado[v])
            fila[final++] = v;
    }

    while (inicio < final) {
        u = fila[inicio++];
        ordem[cont++] = u;
        for (i = 0; i < gr->grau[u]; i++) {
            w = gr->arestas[u][i];
            grau_ent[w]--;
            if (grau_ent[w] == 0 && !trancado[w])
                fila[final++] = w;
        }
    }

    *qtd_ordenados = cont;
    free(fila);
    free(grau_ent);
    return 1;
}