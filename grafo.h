#ifndef GRAFO_H
#define GRAFO_H

/*
 * TAD Grafo direcionado (dígrafo) com lista de adjacência.
 *
 * Cada vértice v guarda um vetor dinâmico com os vértices para onde
 * saem arestas de v. Uma aresta (u, v) significa "u vem antes de v",
 * ou seja, u é pré-requisito de v.
 */

#define TAM_NOME 128

typedef struct grafo Grafo;

/* Cria um grafo com n vértices (0 .. n-1) e nenhuma aresta. */
Grafo *grafo_cria(int n);

/* Libera toda a memória do grafo. */
void grafo_libera(Grafo *g);

/* Insere a aresta u -> v. Retorna 1 se deu certo, 0 se algum índice é inválido. */
int grafo_insere_aresta(Grafo *g, int u, int v);

/* Número de vértices. */
int grafo_num_vertices(const Grafo *g);

/* Número de arestas que saem de v. */
int grafo_grau_saida(const Grafo *g, int v);

/* i-ésimo vizinho de v (0 <= i < grafo_grau_saida(g, v)). */
int grafo_vizinho(const Grafo *g, int v, int i);

/* Nome do vértice (por exemplo, o nome da disciplina). */
void grafo_define_nome(Grafo *g, int v, const char *nome);
const char *grafo_nome(const Grafo *g, int v);

/* Mostra a lista de adjacência na tela. */
void grafo_imprime(const Grafo *g);

#endif
