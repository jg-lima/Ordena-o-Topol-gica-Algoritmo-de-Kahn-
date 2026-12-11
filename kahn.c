#include <stdlib.h>

#include "fila.h"
#include "kahn.h"

int kahn_ordena(const Grafo *g, int *ordem, int *grau_restante)
{
    int n = grafo_num_vertices(g);
    int *grau = calloc(n, sizeof(int));
    Fila *S = fila_cria(n);
    if (grau == NULL || S == NULL) {
        free(grau);
        fila_libera(S);
        return -1;
    }

    /* 1) Grau de entrada de cada vértice: percorre todas as arestas. O(V + E) */
    for (int u = 0; u < n; u++)
        for (int i = 0; i < grafo_grau_saida(g, u); i++)
            grau[grafo_vizinho(g, u, i)]++;

    /* 2) S <- vértices sem arestas de entrada. O(V) */
    for (int v = 0; v < n; v++)
        if (grau[v] == 0)
            fila_insere(S, v);

    /* 3) Enquanto S não estiver vazia. Cada vértice entra e sai de S
     *    no máximo uma vez, e cada aresta é olhada uma única vez:
     *    O(V + E) no total. */
    int k = 0; /* tamanho de L (ordem) */
    while (!fila_vazia(S)) {
        int v;
        fila_remove(S, &v);     /* remova um vértice v de S */
        ordem[k++] = v;         /* insira v em L */

        /* para cada aresta (v, w): "remove" a aresta diminuindo o grau de w */
        for (int i = 0; i < grafo_grau_saida(g, v); i++) {
            int w = grafo_vizinho(g, v, i);
            grau[w]--;
            if (grau[w] == 0)   /* w não tem mais arestas de entrada */
                fila_insere(S, w);
        }
    }

    /* 4) Se sobrou aresta (algum grau > 0), existe ciclo: k < n. */
    if (grau_restante != NULL)
        for (int v = 0; v < n; v++)
            grau_restante[v] = grau[v];

    free(grau);
    fila_libera(S);
    return k;
}
