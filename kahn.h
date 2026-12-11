#ifndef KAHN_H
#define KAHN_H

#include "grafo.h"

/*
 * Ordenação topológica pelo algoritmo de Kahn.
 *
 * Preenche ordem[0 .. k-1] com os vértices na ordem topológica e retorna k.
 * Se k for igual ao número de vértices, a ordenação está completa.
 *
 * Custo: O(V + E).
 */
int kahn_ordena(const Grafo *g, int *ordem);

#endif
