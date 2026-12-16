---
type: resource
tags:
  - grafos
  - pesquisa
  - faculdade
  - idp
  - dfs
  - beecrowd
created: 2026-12-16
updated: 2026-12-16
related:
  - "[[Guia DFS]]"
  - "[[Trilha de questoes DFS]]"
---

# 1076 - Desenhando Labirintos

> **Técnica:** DFS clássica, alcançabilidade · **Trilha DFS:** fase 1, questão 3 · **Enunciado:** [beecrowd 1076](https://judge.beecrowd.com/pt/problems/view/1076)

## O problema em uma frase

Um labirinto sem ciclos é dado por nós e traços; partindo do nó N e voltando a ele sem levantar a caneta, diga o número mínimo de movimentos para desenhar todos os traços.

## Modelando como grafo

- **Vértice:** cada nó do labirinto (no máximo 7×7 = 49).
- **Aresta:** cada traço. Não direcionado, e o mesmo traço pode vir duas vezes (`1 4` e `4 1`).
- **Explícito ou implícito:** explícito.

## Por que essa técnica (e não outra)

Sem ciclos, o desenho é uma árvore. Para sair de N, cobrir todos os traços e voltar, cada traço é percorrido uma vez na ida e uma na volta, exatamente como a DFS faz ao descer e retornar. Então a resposta é 2 × (número de traços), e numa árvore o número de traços é o número de nós menos 1. A DFS a partir de N conta os nós alcançáveis e já descarta traços repetidos, porque um vizinho visitado não é contado de novo.

## O algoritmo passo a passo

1. Leia N, V e A, e as A arestas nos dois sentidos.
2. `dfs(N)` devolve 1 + a soma do que devolvem os filhos não visitados: o número de nós alcançados.
3. Imprima `2 × (nós − 1)`.

**Rastreio do caso 2** (início 1): a DFS alcança 1, 2, 4, 7, 8, 3, ou seja, 6 nós. São 5 traços distintos (o `4 1` repete o `1 4`), e 2 × 5 = 10.

## Complexidade

O(V + A) por caso.

## Armadilhas

- Contar as A arestas da entrada: as repetidas inflam a resposta. Por isso a conta usa os nós.
- Os nós podem começar em 0 (caso 1) ou em 1 (caso 2). O vetor tem 50 posições e é limpo inteiro.
- Se o labirinto tivesse ciclo, nós − 1 deixaria de ser o número de traços. O enunciado garante que não há.

## Código

```cpp
#include <bits/stdc++.h>
using namespace std;

const int MAXV = 50; // labirinto de no maximo 7x7 = 49 nos

vector<int> adj[MAXV];
bool visitado[MAXV];

// devolve quantos nos sao alcancaveis a partir de u
int dfs(int u){
    visitado[u] = true;
    int total = 1;

    for (int v : adj[u]) {
        if (!visitado[v]) total += dfs(v);
    }

    return total;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int t;
    cin >> t;

    while (t--) {
        int inicio, V, A;
        cin >> inicio >> V >> A;

        for (int i = 0; i < MAXV; i++) {
            adj[i].clear();
            visitado[i] = false;
        }

        for (int i = 0; i < A; i++) {
            int a, b;
            cin >> a >> b;
            adj[a].push_back(b);
            adj[b].push_back(a);
        }

        // sem ciclos, o que a DFS alcanca e uma arvore: nos - 1 arestas,
        // e cada aresta e percorrida duas vezes (ida e volta)
        int nos = dfs(inicio);
        cout << 2 * (nos - 1) << "\n";
    }

    return 0;
}
```

Arquivos: `code/beecrowd/1076/sol.cpp` · rodar com `make test X=1076` dentro de `code/beecrowd/`.

Testado localmente com o exemplo do enunciado (`make test` deu OK); não submetido ao juiz.

## Para fixar

1. Faça o rastreio do caso 1 à mão e confira que a DFS alcança os 16 nós.
2. Por que a DFS percorre cada aresta da árvore exatamente duas vezes? Relacione com o "passeio de Euler" de uma árvore (fase 9).
