#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "fila.h"
#include "kahn.h"

/* " (nome)" se o vértice tem nome próprio; vazio se o nome é o próprio número */
static void imprime_nome(const Grafo *g, int v)
{
    char num[16];
    snprintf(num, sizeof num, "%d", v);
    if (strcmp(num, grafo_nome(g, v)) != 0)
        printf(" (%s)", grafo_nome(g, v));
}

static void imprime_graus(const int *grau, int n)
{
    printf("   grau de entrada:");
    for (int v = 0; v < n; v++)
        printf(" %d:%d", v, grau[v]);
    printf("\n");
}

static void imprime_lista(const int *ordem, int k)
{
    printf("[");
    for (int i = 0; i < k; i++)
        printf(i ? ", %d" : "%d", ordem[i]);
    printf("]");
}

int kahn_ordena(const Grafo *g, int *ordem, int *grau_restante, int passo_a_passo)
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

    if (passo_a_passo) {
        printf("Início\n");
        imprime_graus(grau, n);
        printf("   fila S = ");
        fila_imprime(S);
        printf("\n\n");
    }

    /* 3) Enquanto S não estiver vazia. Cada vértice entra e sai de S
     *    no máximo uma vez, e cada aresta é olhada uma única vez:
     *    O(V + E) no total. */
    int k = 0; /* tamanho de L (ordem) */
    int passo = 1;
    while (!fila_vazia(S)) {
        int v;
        fila_remove(S, &v);     /* remova um vértice v de S */
        ordem[k++] = v;         /* insira v em L */

        if (passo_a_passo) {
            printf("Passo %d: sai %d", passo++, v);
            imprime_nome(g, v);
            printf(" da fila e entra em L\n");
        }

        /* para cada aresta (v, w): "remove" a aresta diminuindo o grau de w */
        for (int i = 0; i < grafo_grau_saida(g, v); i++) {
            int w = grafo_vizinho(g, v, i);
            grau[w]--;
            if (passo_a_passo)
                printf("   aresta %d -> %d: grau[%d] passa a %d%s\n", v, w, w, grau[w],
                       grau[w] == 0 ? "  => entra na fila" : "");
            if (grau[w] == 0)   /* w não tem mais arestas de entrada */
                fila_insere(S, w);
        }

        if (passo_a_passo) {
            imprime_graus(grau, n);
            printf("   fila S = ");
            fila_imprime(S);
            printf("\n   L = ");
            imprime_lista(ordem, k);
            printf("\n\n");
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
