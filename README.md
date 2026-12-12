# Ordenação topológica (algoritmo de Kahn)

Projeto final de Estrutura de Dados I (2026.2), prof. Daniel Faustino Lacerda de Souza.

- **Nome:** João Gabriel Lima de Lucena
- **Matrícula:** 20250019797
- **Algoritmo escolhido:** 7. Ordenação topológica (algoritmo de Kahn)
- **Vídeo (YouTube):** https://youtu.be/LC7SIJSPgVM

## O que o programa faz

Lê um grafo direcionado (por exemplo, disciplinas e seus pré-requisitos) e mostra uma
ordenação topológica: uma ordem em que cada vértice aparece depois de todos os que ele
depende. Se o grafo tiver ciclo (dependência circular), o programa informa o erro e lista
os vértices que ficaram de fora por estarem num ciclo ou dependerem de um.

## Compilar

```
make
```

Ou, sem o `make`:

```
gcc -Wall -Wextra -std=c99 -O2 -o kahn main.c grafo.c fila.c kahn.c
```

## Executar

```
./kahn exemplos/materias.txt        # lê de um arquivo
./kahn -p exemplos/materias.txt     # -p mostra o passo a passo (fila S, graus e lista L)
./kahn < exemplos/materias.txt      # também lê da entrada padrão
```

O programa sai com código 0 quando encontra a ordenação e 2 quando o grafo tem ciclo.

## Formato da entrada

```
N M
nome do vértice 0
nome do vértice 1
...
nome do vértice N-1
u v
u v
...            (M linhas de arestas)
```

- `N` é o número de vértices e `M` o número de arestas.
- Em seguida vêm `N` linhas, cada uma com o nome de um vértice, na ordem 0, 1, ..., N-1.
  O nome pode ter espaços e acentos. Para um grafo sem nomes, basta usar o próprio número.
- Depois vêm `M` linhas `u v`, cada uma uma aresta de `u` para `v`, que significa
  "**u vem antes de v**" (u é pré-requisito de v). Os vértices vão de `0` a `N-1`.
- Linhas em branco e linhas que começam com `#` são ignoradas (servem de comentário).

### Exemplo 1: disciplinas (`exemplos/materias.txt`)

10 disciplinas com 11 pré-requisitos, numeradas fora de ordem de propósito. É o exemplo
usado no vídeo. Início do arquivo:

```
# Disciplinas e pré-requisitos.  Aresta "u v" = u é pré-requisito de v
10 11
Inteligência Artificial
Estrutura de Dados II
Cálculo I
...
Cálculo II
# Introdução à Programação -> Estrutura de Dados I
4 6
# Cálculo I -> Cálculo II
2 9
...
```

Saída esperada (`./kahn exemplos/materias.txt`, parte final):

```
Ordenação topológica:
   1. [2] Cálculo I
   2. [4] Introdução à Programação
   3. [8] Matemática Discreta
   4. [9] Cálculo II
   5. [6] Estrutura de Dados I
   6. [5] Probabilidade e Estatística
   7. [1] Estrutura de Dados II
   8. [3] Teoria dos Grafos
   9. [7] Análise e Projeto de Algoritmos
  10. [0] Inteligência Artificial

Ordem: 2 4 8 9 6 5 1 3 7 0
```

### Exemplo 2: grafo pequeno sem nomes (`exemplos/slide.txt`)

Entrada:

```
6 8
0
1
2
3
4
5
2 0
2 4
0 1
0 3
4 3
4 5
3 1
5 1
```

Saída esperada (`./kahn exemplos/slide.txt`):

```
Lista de adjacência (u -> vizinhos):
  [0] 0 -> 1 3
  [1] 1 -> (nenhum)
  [2] 2 -> 0 4
  [3] 3 -> 1
  [4] 4 -> 3 5
  [5] 5 -> 1

Ordenação topológica:
   1. 2
   2. 0
   3. 4
   4. 3
   5. 5
   6. 1

Ordem: 2 0 4 3 5 1
```

### Exemplo 3: grafo com ciclo (`exemplos/ciclo.txt`)

Estrutura de Dados I → Estrutura de Dados II → Teoria dos Grafos → Estrutura de Dados I.
Saída esperada (final):

```
ERRO: o grafo tem ciclo (dependência circular), não existe ordenação topológica.
Foram ordenados 1 de 5 vértices. Ficaram de fora, por estarem num ciclo
ou dependerem de um:
  [1] Estrutura de Dados I
  [2] Estrutura de Dados II
  [3] Teoria dos Grafos
  [4] Trabalho de Conclusão
```

## Organização do código

| Arquivo | Conteúdo |
|---|---|
| `grafo.h` / `grafo.c` | TAD Grafo direcionado com lista de adjacência (um vetor dinâmico de vizinhos por vértice) e nome de cada vértice |
| `fila.h` / `fila.c` | TAD Fila de inteiros em vetor circular (inserção e remoção em O(1)) |
| `kahn.h` / `kahn.c` | O algoritmo de Kahn (`kahn_ordena`) |
| `main.c` | Leitura da entrada, chamada do algoritmo e impressão do resultado |

Não foi reaproveitado código do repositório exemplosed1.

## Como o algoritmo funciona

1. Calcula o **grau de entrada** de cada vértice (quantas arestas chegam nele).
2. Coloca na fila `S` todos os vértices com grau de entrada 0, que não dependem de ninguém.
3. Enquanto `S` não estiver vazia: remove um vértice `v` de `S` e o coloca no fim da lista `L`.
   Para cada aresta `v → w`, diminui o grau de entrada de `w` (é como apagar a aresta). Se
   o grau de `w` chegar a 0, `w` entra em `S`.
4. Se `L` tiver todos os vértices, ela é a ordenação topológica. Se faltar algum, sobrou
   aresta no grafo e existe ciclo, porque os vértices de um ciclo nunca chegam a grau 0.

## Complexidade

**Tempo O(V + E)**, onde V é o número de vértices e E o de arestas:

- calcular os graus de entrada percorre cada lista de adjacência uma vez: O(V + E);
- montar a fila inicial olha cada vértice uma vez: O(V);
- no laço principal, cada vértice entra e sai da fila no máximo uma vez (O(V)) e cada
  aresta é examinada uma única vez, quando o vértice de origem sai da fila (O(E)).

**Espaço O(V + E)**: a lista de adjacência guarda as E arestas, e o vetor de graus, a fila
e a lista L têm tamanho V.

Para comparação, testar todas as ordens possíveis (força bruta) custaria O(V! · E).
