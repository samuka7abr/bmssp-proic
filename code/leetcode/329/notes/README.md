---
type: resource
tags:
  - grafos
  - pesquisa
  - faculdade
  - idp
  - dfs
  - leetcode
created: 2026-12-22
updated: 2026-12-22
related:
  - "[[Guia DFS]]"
  - "[[Trilha de questoes DFS]]"
---

# LC 329 - Longest Increasing Path in a Matrix

> **Técnica:** DFS com memoização em DAG implícito · **Trilha DFS:** fase 3 · **Enunciado:** [LeetCode 329](https://leetcode.com/problems/longest-increasing-path-in-a-matrix/)

## O problema em uma frase

Numa matriz m×n, quantas células tem o maior caminho que pode começar em qualquer posição e andar nas quatro direções, sempre passando para um valor estritamente maior?

## Modelando como grafo

- **Vértice:** cada célula (l, c).
- **Aresta:** um arco de uma célula para cada vizinha ortogonal de valor maior.
- **Explícito ou implícito:** implícito. Os vetores `dl` e `dc` dão as quatro vizinhas na hora da DFS.

O grafo é um DAG. Em um ciclo, a sequência teria de subir a cada arco e voltar ao valor de partida. A regra de crescimento estrito impede isso.

## Por que essa técnica (e não outra)

A DFS em pós-ordem calcula primeiro o melhor caminho que começa em cada vizinha de valor maior. Ao voltar, a célula atual soma 1 ao maior desses comprimentos. Se nenhum arco sai da célula, o caminho tem comprimento 1.

Dois caminhos podem chegar à mesma célula e compartilhar dali em diante o mesmo trecho crescente. A memoização evita percorrer esse trecho de novo. A DFS já resolve as dependências na ordem em que precisa delas.

## O algoritmo passo a passo

1. Comece com `memo` cheio de zeros. Zero indica que o resultado da célula ainda não foi calculado.
2. Em `dfs(l, c)`, devolva `memo[l][c]` se já estiver preenchido. Comece `melhor` em 1 para contar a célula atual.
3. Para cada vizinha maior dentro da matriz, tente `1 + dfs(nl, nc)`. Guarde o maior valor em `memo[l][c]` depois de explorar as vizinhas.
4. Chame a DFS para cada célula. O maior resultado é a resposta.

**Rastreio do exemplo 1** com `[[9,9,4],[6,6,8],[2,1,1]]`, usando índices a partir de zero. A tabela mostra as células de um caminho máximo na ordem em que seus valores entram no memo.

| Célula | Valor | Comprimento no memo |
|---|---:|---:|
| (0,0) | 9 | 1 |
| (1,0) | 6 | 2, usando (0,0) |
| (2,0) | 2 | 3, usando (1,0) |
| (2,1) | 1 | 4, usando (2,0) |

Quando a DFS chega a (2,1), também pode subir para o 6 em (1,1). Essa opção dá 3 células. Ir para a esquerda dá 4 e forma o caminho 1 → 2 → 6 → 9.

## Complexidade

Tempo O(m·n). Cada célula é calculada uma vez, examinando até quatro vizinhas. Espaço O(m·n) para a tabela e para a pilha no pior caso, quando um caminho crescente passa pela matriz inteira.

## Armadilhas

- Pule vizinhas com valor menor **ou igual**. Permitir igualdade criaria um ciclo de ida e volta entre duas células iguais.
- Conte células. Uma célula sem vizinha maior já vale 1.
- O melhor caminho pode começar em qualquer célula, inclusive no meio da matriz.
- Submeta só a parte acima do marcador do driver local. O `main` lê pares `m n` e suas matrizes até o EOF.

## Código

```cpp
#include <bits/stdc++.h>
using namespace std;

const int dl[4] = {1, -1, 0, 0};
const int dc[4] = {0, 0, 1, -1};

class Solution {
    int m, n;
    vector<vector<int>> memo;

    int dfs(const vector<vector<int>>& matriz, int l, int c) {
        if (memo[l][c] != 0) return memo[l][c];

        int melhor = 1;
        for (int i = 0; i < 4; i++) {
            int nl = l + dl[i];
            int nc = c + dc[i];

            if (nl < 0 || nl >= m || nc < 0 || nc >= n) continue;
            if (matriz[nl][nc] <= matriz[l][c]) continue;

            melhor = max(melhor, 1 + dfs(matriz, nl, nc));
        }

        // guarda o resultado depois de explorar os vizinhos
        return memo[l][c] = melhor;
    }

public:
    int longestIncreasingPath(vector<vector<int>>& matriz) {
        if (matriz.empty()) return 0;
        m = matriz.size();
        n = matriz[0].size();
        memo.assign(m, vector<int>(n, 0));

        int resposta = 0;
        for (int l = 0; l < m; l++)
            for (int c = 0; c < n; c++)
                resposta = max(resposta, dfs(matriz, l, c));

        return resposta;
    }
};

// ---- driver local, não submeter ----
int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int m, n;
    while (cin >> m >> n) {
        vector<vector<int>> matriz(m, vector<int>(n));
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                cin >> matriz[i][j];

        Solution sol;
        cout << sol.longestIncreasingPath(matriz) << "\n";
    }

    return 0;
}
```

Arquivos `code/leetcode/329/sol.cpp`, `IO/i.txt` e `IO/o.txt`. Rode `make test X=329` dentro de `code/leetcode/`.

Testado localmente com os três exemplos oficiais (4, 4 e 1), matrizes vazias, valores iguais, um anel 2×2, uma linha decrescente, diagonais proibidas, o valor máximo de `int` e um caminho de 40.000 células. Também conferi 1.000 matrizes pequenas por enumeração de caminhos. Sem submissão ao juiz.

## Para fixar

1. Trace a DFS no segundo exemplo e veja de onde sai o caminho 3 → 4 → 5 → 6.
2. Monte uma matriz em que duas células menores apontem para a mesma vizinha maior. Em qual chamada a DFS reaproveita o memo?
3. Se cada aresta apontasse para uma vizinha de valor menor, o maior comprimento mudaria?
