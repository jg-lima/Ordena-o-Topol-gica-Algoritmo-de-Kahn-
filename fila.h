#ifndef FILA_H
#define FILA_H

/*
 * TAD Fila de inteiros, implementada com vetor circular.
 * No algoritmo de Kahn cada vértice entra na fila no máximo uma vez,
 * então uma fila com capacidade n (número de vértices) basta.
 */

typedef struct fila Fila;

Fila *fila_cria(int capacidade);
void fila_libera(Fila *f);

/* Retorna 1 se inseriu, 0 se a fila está cheia. O(1). */
int fila_insere(Fila *f, int x);

/* Remove o primeiro elemento e guarda em *x. Retorna 0 se a fila está vazia. O(1). */
int fila_remove(Fila *f, int *x);

int fila_vazia(const Fila *f);
int fila_tamanho(const Fila *f);

/* Mostra o conteúdo, do primeiro ao último, no formato [a, b, c]. */
void fila_imprime(const Fila *f);

#endif
