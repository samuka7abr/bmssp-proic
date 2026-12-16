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

# 1082 - Componentes Conexos

> **Técnica:** DFS clássica, listar componentes · **Trilha DFS:** fase 1, questão 1 ★ · **Enunciado:** [beecrowd 1082](https://judge.beecrowd.com/pt/problems/view/1082)

## O problema em uma frase

Dado um grafo não direcionado com vértices `a`, `b`, `c`, ... (no máximo 26), imprima cada componente conexo numa linha, com as letras em ordem e uma vírgula depois de cada uma, e no fim quantos componentes existem.

## Modelando como grafo

- **Vértice:** cada letra, de `a` até a V-ésima letra.
- **Aresta:** cada par `x y` da entrada. Não direcionado.
- **Explícito ou implícito:** explícito. Com 26 vértices no máximo, uma matriz de adjacência 26×26 basta e já ignora arestas repetidas.

## Por que essa técnica (e não outra)

É o molde da fase: uma DFS a partir de um vértice visita exatamente o componente dele. Percorrer os vértices em ordem e iniciar uma DFS em cada um ainda não visitado separa o grafo em componentes. BFS ou DSU dariam a mesma resposta; a questão existe para fixar o laço "para cada vértice não visitado, dispare uma DFS".

## O algoritmo passo a passo

1. Zere a matriz e o vetor `visitado` a cada caso.
2. Para u = `a`, `b`, ... em ordem: se u não foi visitado, rode `dfs(u)`, que marca u, guarda u na lista do componente e desce em cada vizinho não visitado.
3. Ordene a lista e imprima cada letra seguida de vírgula. Some 1 no contador.
4. Imprima `K connected components` e uma linha em branco.

Como u vai de `a` em diante, cada componente aparece na ordem da sua menor letra, que é a ordem do exemplo.

**Rastreio do caso 1** (V = 3, aresta a–c):

| u | Visitado antes? | DFS visita | Imprime |
|---|---|---|---|
| a | não | a, c | `a,c,` |
| b | não | b | `b,` |
| c | sim (pela DFS de a) | | |

## Complexidade

O(V²) por caso, por causa da matriz. Com V ≤ 26, é constante.

## Armadilhas

- A vírgula vem depois de **toda** letra, inclusive a última (`a,c,`).
- A linha em branco sai depois de todo caso, inclusive o último.
- A DFS visita na ordem dos vizinhos, que nem sempre é a ordem alfabética (no caso 2, a DFS de `a` visita a, b, c, g, mas em outro grafo poderia sair a, g, b). Por isso o `sort` antes de imprimir.
- Esquecer de limpar `adj` e `visitado` entre os casos.

## Código

```cpp
#include <bits/stdc++.h>
using namespace std;

bool adj[26][26];
bool visitado[26];
int V;

// visita tudo que e alcancavel a partir de u e guarda em comp
void dfs(int u, vector<int>& comp){
    visitado[u] = true;
    comp.push_back(u);

    for (int v = 0; v < V; v++) {
        if (adj[u][v] && !visitado[v]) dfs(v, comp);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int n;
    cin >> n;

    for (int caso = 1; caso <= n; caso++) {
        int E;
        cin >> V >> E;

        memset(adj, false, sizeof(adj));
        memset(visitado, false, sizeof(visitado));

        for (int i = 0; i < E; i++) {
            char a, b;
            cin >> a >> b;
            adj[a - 'a'][b - 'a'] = true;
            adj[b - 'a'][a - 'a'] = true;
        }

        cout << "Case #" << caso << ":\n";

        int componentes = 0;
        for (int u = 0; u < V; u++) {
            if (visitado[u]) continue;

            vector<int> comp;
            dfs(u, comp);
            sort(comp.begin(), comp.end());

            for (int v : comp) cout << (char)('a' + v) << ',';
            cout << '\n';
            componentes++;
        }

        cout << componentes << " connected components\n\n";
    }

    return 0;
}
```

Arquivos: `code/beecrowd/1082/sol.cpp` · rodar com `make test X=1082` dentro de `code/beecrowd/`.

Testado localmente com o exemplo do enunciado (`make test` deu OK); não submetido ao juiz.

## Para fixar

1. Troque a matriz por lista de adjacência. O que muda na complexidade?
2. Resolva de novo com DSU (union-find) e compare o tamanho do código.
3. Próxima: [[1835 - Promessa de Campanha]], que só pede a contagem.
