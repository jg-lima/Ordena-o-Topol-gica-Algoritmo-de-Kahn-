/*
 * Ordenação topológica (algoritmo de Kahn).
 *
 * Etapa atual: monta o grafo do exemplo do slide direto no código
 * e mostra a lista de adjacência, para testar o TAD Grafo.
 */
#include <stdio.h>

#include "grafo.h"

int main(void)
{
    /* grafo do exemplo: 6 vértices, aresta u v = u vem antes de v */
    int arestas[][2] = {
        {2, 0}, {2, 4}, {0, 1}, {0, 3}, {4, 3}, {4, 5}, {3, 1}, {5, 1}
    };
    int m = sizeof(arestas) / sizeof(arestas[0]);

    Grafo *g = grafo_cria(6);
    if (g == NULL) {
        fprintf(stderr, "Erro: memória insuficiente.\n");
        return 1;
    }
    for (int i = 0; i < m; i++)
        grafo_insere_aresta(g, arestas[i][0], arestas[i][1]);

    grafo_imprime(g);

    grafo_libera(g);
    return 0;
}
