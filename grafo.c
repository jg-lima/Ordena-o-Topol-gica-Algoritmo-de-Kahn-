#include <stdio.h>
#include <stdlib.h>

#include "grafo.h"

struct grafo {
    int n;              /* número de vértices */
    int *grau;          /* grau[v]: quantas arestas saem de v */
    int *capacidade;    /* capacidade[v]: tamanho alocado de adj[v] */
    int **adj;          /* adj[v][i]: i-ésimo vizinho de v */
};

Grafo *grafo_cria(int n)
{
    if (n <= 0)
        return NULL;
    Grafo *g = malloc(sizeof(Grafo));
    if (g == NULL)
        return NULL;
    g->n = n;
    g->grau = calloc(n, sizeof(int));
    g->capacidade = calloc(n, sizeof(int));
    g->adj = calloc(n, sizeof(int *));
    if (!g->grau || !g->capacidade || !g->adj) {
        grafo_libera(g);
        return NULL;
    }
    return g;
}

void grafo_libera(Grafo *g)
{
    if (g == NULL)
        return;
    if (g->adj)
        for (int v = 0; v < g->n; v++)
            free(g->adj[v]);
    free(g->adj);
    free(g->grau);
    free(g->capacidade);
    free(g);
}

int grafo_insere_aresta(Grafo *g, int u, int v)
{
    if (g == NULL || u < 0 || u >= g->n || v < 0 || v >= g->n)
        return 0;
    /* dobra o vetor de u quando ele enche */
    if (g->grau[u] == g->capacidade[u]) {
        int nova = g->capacidade[u] == 0 ? 4 : 2 * g->capacidade[u];
        int *p = realloc(g->adj[u], nova * sizeof(int));
        if (p == NULL)
            return 0;
        g->adj[u] = p;
        g->capacidade[u] = nova;
    }
    g->adj[u][g->grau[u]++] = v;
    return 1;
}

int grafo_num_vertices(const Grafo *g)
{
    return g->n;
}

int grafo_grau_saida(const Grafo *g, int v)
{
    return g->grau[v];
}

int grafo_vizinho(const Grafo *g, int v, int i)
{
    return g->adj[v][i];
}

void grafo_imprime(const Grafo *g)
{
    printf("Lista de adjacência (u -> vizinhos):\n");
    for (int v = 0; v < g->n; v++) {
        printf("  [%d] ->", v);
        if (g->grau[v] == 0)
            printf(" (nenhum)");
        for (int i = 0; i < g->grau[v]; i++)
            printf(" %d", g->adj[v][i]);
        printf("\n");
    }
}
