#include <stdio.h>
#include <stdlib.h>

#include "fila.h"

struct fila {
    int *dados;
    int capacidade;
    int inicio;     /* posição do primeiro elemento */
    int qtd;        /* quantos elementos há na fila */
};

Fila *fila_cria(int capacidade)
{
    if (capacidade <= 0)
        return NULL;
    Fila *f = malloc(sizeof(Fila));
    if (f == NULL)
        return NULL;
    f->dados = malloc(capacidade * sizeof(int));
    if (f->dados == NULL) {
        free(f);
        return NULL;
    }
    f->capacidade = capacidade;
    f->inicio = 0;
    f->qtd = 0;
    return f;
}

void fila_libera(Fila *f)
{
    if (f == NULL)
        return;
    free(f->dados);
    free(f);
}

int fila_insere(Fila *f, int x)
{
    if (f->qtd == f->capacidade)
        return 0;
    int fim = (f->inicio + f->qtd) % f->capacidade;
    f->dados[fim] = x;
    f->qtd++;
    return 1;
}

int fila_remove(Fila *f, int *x)
{
    if (f->qtd == 0)
        return 0;
    *x = f->dados[f->inicio];
    f->inicio = (f->inicio + 1) % f->capacidade;
    f->qtd--;
    return 1;
}

int fila_vazia(const Fila *f)
{
    return f->qtd == 0;
}

int fila_tamanho(const Fila *f)
{
    return f->qtd;
}

void fila_imprime(const Fila *f)
{
    printf("[");
    for (int i = 0; i < f->qtd; i++) {
        if (i > 0)
            printf(", ");
        printf("%d", f->dados[(f->inicio + i) % f->capacidade]);
    }
    printf("]");
}
