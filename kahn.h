#ifndef KAHN_H
#define KAHN_H

#include "grafo.h"

/*
 * Ordenação topológica pelo algoritmo de Kahn.
 *
 * Preenche ordem[0 .. k-1] com os vértices na ordem topológica e retorna k.
 *   - se k == número de vértices, a ordenação está completa;
 *   - se k <  número de vértices, o grafo tem ciclo: os vértices que
 *     ficaram de fora estão num ciclo ou dependem de um.
 * Se grau_restante não for NULL, recebe o grau de entrada que sobrou em
 * cada vértice (é > 0 justamente nos que ficaram de fora).
 * Se passo_a_passo for 1, mostra a fila e os graus a cada iteração.
 *
 * Custo: O(V + E).
 */
int kahn_ordena(const Grafo *g, int *ordem, int *grau_restante, int passo_a_passo);

#endif
