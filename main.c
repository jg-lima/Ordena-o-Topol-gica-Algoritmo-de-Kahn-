/*
 * Ordenação topológica (algoritmo de Kahn).
 *
 * Lê o grafo de um arquivo (ou da entrada padrão), mostra a lista de
 * adjacência e a ordenação topológica obtida pelo algoritmo de Kahn,
 * ou informa que existe ciclo (dependência circular).
 *
 * Uso:  ./kahn [-p] [arquivo]
 *   -p       mostra o passo a passo (fila S, graus de entrada e lista L)
 *   arquivo  entrada no formato descrito no README; sem arquivo, lê da entrada padrão
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "grafo.h"
#include "kahn.h"

#define TAM_LINHA 512

/* Lê a próxima linha útil (pula linhas vazias e comentários com #). */
static int le_linha(FILE *arq, char *buf, int *num_linha)
{
    while (fgets(buf, TAM_LINHA, arq) != NULL) {
        (*num_linha)++;
        buf[strcspn(buf, "\r\n")] = '\0';
        char *p = buf;
        while (*p == ' ' || *p == '\t')
            p++;
        if (*p == '\0' || *p == '#')
            continue;
        memmove(buf, p, strlen(p) + 1);
        return 1;
    }
    return 0;
}

/* "[v] nome", ou só "v" quando o nome é o próprio número */
static void imprime_vertice(const Grafo *g, int v)
{
    char num[16];
    snprintf(num, sizeof num, "%d", v);
    if (strcmp(num, grafo_nome(g, v)) == 0)
        printf("%d", v);
    else
        printf("[%d] %s", v, grafo_nome(g, v));
}

static Grafo *le_grafo(FILE *arq)
{
    char linha[TAM_LINHA];
    int nl = 0, n, m;

    if (!le_linha(arq, linha, &nl) || sscanf(linha, "%d %d", &n, &m) != 2 || n <= 0 || m < 0) {
        fprintf(stderr, "Erro na linha %d: esperava \"N M\" (vértices e arestas).\n", nl);
        return NULL;
    }
    Grafo *g = grafo_cria(n);
    if (g == NULL) {
        fprintf(stderr, "Erro: memória insuficiente.\n");
        return NULL;
    }
    for (int v = 0; v < n; v++) {
        if (!le_linha(arq, linha, &nl)) {
            fprintf(stderr, "Erro: faltou o nome do vértice %d.\n", v);
            grafo_libera(g);
            return NULL;
        }
        grafo_define_nome(g, v, linha);
    }
    for (int i = 0; i < m; i++) {
        int u, v;
        if (!le_linha(arq, linha, &nl) || sscanf(linha, "%d %d", &u, &v) != 2) {
            fprintf(stderr, "Erro na linha %d: esperava a aresta %d de %d no formato \"u v\".\n",
                    nl, i + 1, m);
            grafo_libera(g);
            return NULL;
        }
        if (!grafo_insere_aresta(g, u, v)) {
            fprintf(stderr, "Erro na linha %d: aresta %d -> %d usa vértice fora de 0..%d.\n",
                    nl, u, v, n - 1);
            grafo_libera(g);
            return NULL;
        }
    }
    return g;
}

int main(int argc, char *argv[])
{
    int passo_a_passo = 0;
    const char *caminho = NULL;
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-p") == 0)
            passo_a_passo = 1;
        else
            caminho = argv[i];
    }

    FILE *arq = stdin;
    if (caminho != NULL && (arq = fopen(caminho, "r")) == NULL) {
        perror(caminho);
        return 1;
    }
    Grafo *g = le_grafo(arq);
    if (arq != stdin)
        fclose(arq);
    if (g == NULL)
        return 1;

    int n = grafo_num_vertices(g);
    grafo_imprime(g);
    printf("\n");

    int *ordem = malloc(n * sizeof(int));
    int *resto = malloc(n * sizeof(int));
    if (ordem == NULL || resto == NULL) {
        fprintf(stderr, "Erro: memória insuficiente.\n");
        free(ordem);
        free(resto);
        grafo_libera(g);
        return 1;
    }

    int k = kahn_ordena(g, ordem, resto, passo_a_passo);

    if (k == n) {
        printf("Ordenação topológica:\n");
        for (int i = 0; i < n; i++) {
            printf("  %2d. ", i + 1);
            imprime_vertice(g, ordem[i]);
            printf("\n");
        }
        printf("\nOrdem: ");
        for (int i = 0; i < n; i++)
            printf(i ? " %d" : "%d", ordem[i]);
        printf("\n");
    } else {
        printf("ERRO: o grafo tem ciclo (dependência circular), não existe ordenação topológica.\n");
        printf("Foram ordenados %d de %d vértices. Ficaram de fora, por estarem num ciclo\n"
               "ou dependerem de um:\n", k, n);
        for (int v = 0; v < n; v++)
            if (resto[v] > 0) {
                printf("  ");
                imprime_vertice(g, v);
                printf("\n");
            }
    }

    free(ordem);
    free(resto);
    grafo_libera(g);
    return k == n ? 0 : 2;
}
