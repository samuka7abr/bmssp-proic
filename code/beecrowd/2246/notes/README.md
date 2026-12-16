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

# 2246 - Ladrilhos

> **Técnica:** DFS clássica, flood fill em grid · **Trilha DFS:** fase 1, questão 4 · **Enunciado:** [beecrowd 2246](https://judge.beecrowd.com/pt/problems/view/2246)

## O problema em uma frase

Um mosaico H×L tem cores (inteiros ≥ 1) e buracos (0); todos os buracos serão tapados com uma única cor, nova ou já existente, e a escolha deve deixar a menor área monocromática (células da mesma cor ligadas pelo lado) a menor possível. Imprima esse tamanho.

## Modelando como grafo

- **Vértice:** cada célula do grid (até 200×200 = 40000).
- **Aresta:** entre células vizinhas na horizontal ou vertical com o mesmo número.
- **Explícito ou implícito:** implícito, os vizinhos saem dos vetores `dl`/`dc`.

## Por que essa técnica (e não outra)

O truque está na escolha da cor. Pintar os buracos com uma cor que já existe só pode juntar regiões e aumentar áreas. Pintar com uma cor **nova** deixa as regiões coloridas como estão e transforma cada região conexa de buracos numa área própria. Então a melhor escolha é sempre a cor nova, e a resposta é o tamanho da menor região do grid tratando o 0 como mais uma cor.

Com isso, o problema vira flood fill: uma DFS por região, que devolve o tamanho dela.

## O algoritmo passo a passo

1. Leia o grid.
2. Para cada célula não visitada, rode a DFS a partir dela: só passa para vizinhos com o mesmo número e conta as células.
3. Guarde o mínimo dos tamanhos.

A DFS usa uma pilha explícita em vez de recursão. Uma região pode ter as 40000 células, e 40000 chamadas recursivas podem estourar a pilha em juízes com pilha pequena. A ordem de visita é diferente da recursiva, mas o conjunto visitado é o mesmo, e é só isso que importa aqui.

**Exemplo 3:** os três buracos estão isolados entre si (nenhum par é vizinho pelo lado). Pintados com cor nova, cada um vira uma área de tamanho 1, e a resposta é 1. Se fossem pintados de 2, tudo viraria uma área só.

## Complexidade

O(H × L): cada célula entra na pilha uma vez.

## Armadilhas

- Ignorar os buracos e responder só com as regiões coloridas: o exemplo 3 daria 4 em vez de 1.
- Marcar `visitado` só ao retirar da pilha: a mesma célula entra várias vezes e o tamanho sai errado. O código marca ao empilhar.
- Diagonal não conta como vizinha.

## Código

```cpp
#include <bits/stdc++.h>
using namespace std;

const int dl[4] = {1, -1, 0, 0};
const int dc[4] = {0, 0, 1, -1};

int H, L;
int grid[200][200];
bool visitado[200][200];

// DFS com pilha explicita: uma regiao pode ter 40000 celulas,
// fundo demais para a recursao em alguns juizes
int dfs(int li, int ci){
    int cor = grid[li][ci];
    int tamanho = 0;

    stack<pair<int, int>> pilha;
    visitado[li][ci] = true;
    pilha.push(make_pair(li, ci));

    while (!pilha.empty()) {
        int l = pilha.top().first;
        int c = pilha.top().second;
        pilha.pop();
        tamanho++;

        for (int i = 0; i < 4; i++) {
            int nl = l + dl[i];
            int nc = c + dc[i];

            if (nl < 0 || nl >= H || nc < 0 || nc >= L) continue;
            if (visitado[nl][nc] || grid[nl][nc] != cor) continue;

            visitado[nl][nc] = true;
            pilha.push(make_pair(nl, nc));
        }
    }

    return tamanho;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> H >> L;
    for (int l = 0; l < H; l++)
        for (int c = 0; c < L; c++)
            cin >> grid[l][c];

    // o buraco (0) entra como uma cor qualquer: pintar os buracos com
    // uma cor nova deixa cada regiao de buracos como uma area separada
    int menor = INT_MAX;
    for (int l = 0; l < H; l++)
        for (int c = 0; c < L; c++)
            if (!visitado[l][c]) menor = min(menor, dfs(l, c));

    cout << menor << "\n";

    return 0;
}
```

Arquivos: `code/beecrowd/2246/sol.cpp` · rodar com `make test X=2246` dentro de `code/beecrowd/`.

Testado localmente com os três exemplos do enunciado: o 1 está em `IO/` (`make test` deu OK) e os exemplos 2 e 3 deram 3 e 1, como esperado. Os exemplos vieram de um espelho do enunciado. Não submetido ao juiz.

## Para fixar

1. Reescreva a DFS recursiva e teste com um grid 200×200 todo da mesma cor. Estoura?
2. Compare com o [[3061 - Manchas de Pele]], que faz o flood fill com BFS.
