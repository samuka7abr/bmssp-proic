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

# 1835 - Promessa de Campanha

> **Técnica:** DFS clássica, contar componentes · **Trilha DFS:** fase 1, questão 2 · **Enunciado:** [beecrowd 1835](https://judge.beecrowd.com/pt/problems/view/1835)

## O problema em uma frase

Dados N pontos e M estradas asfaltadas de mão dupla, diga se já dá para ir de qualquer ponto a qualquer outro ou quantas estradas novas, no mínimo, ainda faltam.

## Modelando como grafo

- **Vértice:** cada ponto, numerado de 1 a N.
- **Aresta:** cada estrada asfaltada. Não direcionada.
- **Explícito ou implícito:** explícito, lista de adjacência.

## Por que essa técnica (e não outra)

Com K componentes, uma estrada nova une no máximo dois deles, então são precisas pelo menos K − 1. E K − 1 bastam: ligue um representante de cada componente ao do componente seguinte. A resposta se reduz a contar componentes, que é o laço da [[1082 - Componentes Conexos]] sem imprimir os vértices.

## O algoritmo passo a passo

1. Limpe `adj` e `visitado` para os N pontos.
2. Leia as M arestas nos dois sentidos.
3. Para u de 1 a N: se u não foi visitado, `dfs(u)` e `componentes++`.
4. Se `componentes == 1`, a promessa foi cumprida. Senão, faltam `componentes − 1`.

**Rastreio do caso 3** (N = 3, M = 0): cada ponto é um componente sozinho, as três DFS são disparadas, K = 3, faltam 2.

## Complexidade

O(N + M) por caso.

## Armadilhas

- N e M vêm em linhas separadas; com `cin` isso não importa.
- M pode ser 0: o laço de leitura não roda e cada ponto é um componente.
- O texto da saída tem `falta(m)` e `estrada(s)` literais, sem flexionar o plural.

## Código

```cpp
#include <bits/stdc++.h>
using namespace std;

vector<int> adj[101];
bool visitado[101];

void dfs(int u){
    visitado[u] = true;

    for (int v : adj[u]) {
        if (!visitado[v]) dfs(v);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int t;
    cin >> t;

    for (int caso = 1; caso <= t; caso++) {
        int n, m;
        cin >> n >> m;

        for (int i = 1; i <= n; i++) {
            adj[i].clear();
            visitado[i] = false;
        }

        for (int i = 0; i < m; i++) {
            int x, y;
            cin >> x >> y;
            adj[x].push_back(y);
            adj[y].push_back(x);
        }

        // cada DFS iniciada aqui descobre um componente novo
        int componentes = 0;
        for (int u = 1; u <= n; u++) {
            if (!visitado[u]) {
                dfs(u);
                componentes++;
            }
        }

        cout << "Caso #" << caso << ": ";
        if (componentes == 1) cout << "a promessa foi cumprida\n";
        else cout << "ainda falta(m) " << componentes - 1 << " estrada(s)\n";
    }

    return 0;
}
```

Arquivos: `code/beecrowd/1835/sol.cpp` · rodar com `make test X=1835` dentro de `code/beecrowd/`.

Testado localmente com o exemplo do enunciado (`make test` deu OK); não submetido ao juiz. O exemplo veio de um espelho do enunciado, não da página do beecrowd.

## Para fixar

1. Prove que K − 1 é mínimo: o que acontece com o número de componentes ao adicionar uma aresta?
2. Adapte para também imprimir quais estradas construir (é o CSES 1666 · Building Roads, nos extras da fase 1).
