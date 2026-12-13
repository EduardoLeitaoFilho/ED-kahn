#ifndef GRAFO_H
#define GRAFO_H

typedef struct grafo Grafo;


Grafo* cria_Grafo(int nro_vert, int grau_max, int eh_ponderado);
void libera_Grafo(Grafo* gr);


int insereAresta(Grafo* gr, int orig, int dest, int eh_digrafo, float peso);
int removeAresta(Grafo* gr, int orig, int dest, int eh_digrafo);


void imprime_Grafo(Grafo* gr);


int buscaProfundidade_Grafo(Grafo* gr, int ini, int* ordem);
int buscaProfundidadeIterativa_Grafo(Grafo* gr, int ini, int* ordem);
int buscaLargura_Grafo(Grafo* gr, int ini, int* ordem, int* dist, int* ant);
void imprimeCaminho(int* ant, int v);


int ordenacaoTopologica_Grafo(Grafo* gr, int* ordem);
int ordenacaoTopologicaTrancados_Grafo(Grafo* gr, const int* trancado, int* ordem, int* qtd_ordenados);

#endif
