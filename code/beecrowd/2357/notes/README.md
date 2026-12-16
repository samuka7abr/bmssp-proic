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

# 2357 - Violência em Sildávia

> **Técnica:** detecção de ciclo em grafo não dirigido · **Trilha DFS:** fase 2, questão 7 ★ · **Enunciado:** [beecrowd 2357](https://judge.beecrowd.com/pt/problems/view/2357)

## O problema em uma frase

O mapa de cidades e vias de mão dupla é seguro se entre duas cidades quaisquer existe no máximo um caminho; para cada mapa, imprima `Seguro` ou `Inseguro`.

## Modelando como grafo

- **Vértice:** cada cidade, de 1 a N (até 10000).
- **Aresta:** cada via, não dirigida. Pode haver via repetida e laço (`1 1`).
- **Explícito ou implícito:** explícito, lista de adjacência com o id de cada aresta.

## Por que essa técnica (e não outra)

"No máximo um caminho entre quaisquer dois vértices" é a definição de floresta, ou seja, grafo sem ciclo. Numa DFS em grafo não dirigido, toda aresta que leva a um vértice já visitado, e que não é a aresta pela qual se chegou, fecha um ciclo.

O detalhe é como reconhecer "a aresta pela qual se chegou". Comparar pelo vértice pai falha com aresta repetida: com duas vias 1–2, ao chegar em 2 vindo de 1, as duas entradas de 1 na lista de 2 seriam puladas e o ciclo de tamanho 2 passaria despercebido. Comparando pelo **id da aresta**, só a via usada é pulada, a cópia aponta para um visitado e acusa o ciclo. O laço `1 1` também cai nessa regra: na lista de 1 aparece o próprio 1, já visitado, com id diferente de −1.

## O algoritmo passo a passo

1. Leia N e M até o fim da entrada. Guarde cada aresta i como `(b, i)` em `adj[a]` e `(a, i)` em `adj[b]`.
2. Para cada cidade não visitada, `dfs(u, -1)`.
3. Na DFS de u: marque u; para cada `(v, id)`, pule se `id` é a aresta de chegada; se v já foi visitado, achou ciclo; senão desça em v com `id`.
4. Ciclo em qualquer componente: `Inseguro`.

**Rastreio do caso 2** (triângulo 1–2–3): dfs(1) desce para 2 pela aresta 0, dfs(2) desce para 3 pela aresta 1, e em 3 a aresta 2 leva ao 1, já visitado e diferente da aresta 1. Ciclo.

## Complexidade

O(N + M) por caso.

## Armadilhas

- Grafo desconexo: um componente sem ciclo não prova nada, é preciso olhar todos.
- Aresta repetida e laço: os dois tornam o mapa inseguro, e é por isso que o pai é a aresta, não o vértice.
- Os casos são separados por linha em branco e terminam no EOF. `while (cin >> n >> m)` ignora as linhas em branco.
- Uma alternativa sem DFS: o grafo é floresta se e só se M = N − (número de componentes), contando as arestas repetidas e os laços. Serve para conferir.

## Código

```cpp
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 10001;

// adj[u] guarda pares (vizinho, id da aresta)
vector<pair<int, int>> adj[MAXN];
bool visitado[MAXN];

// true se a DFS a partir de u encontra um ciclo.
// pula so a aresta pela qual chegou (pelo id, nao pelo vertice),
// assim aresta repetida e laco contam como ciclo
bool dfs(int u, int arestaPai){
    visitado[u] = true;

    for (auto [v, id] : adj[u]) {
        if (id == arestaPai) continue;
        if (visitado[v]) return true;
        if (dfs(v, id)) return true;
    }

    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int n, m;
    while (cin >> n >> m) {
        for (int i = 1; i <= n; i++) {
            adj[i].clear();
            visitado[i] = false;
        }

        for (int i = 0; i < m; i++) {
            int a, b;
            cin >> a >> b;
            adj[a].push_back(make_pair(b, i));
            adj[b].push_back(make_pair(a, i));
        }

        bool ciclo = false;
        for (int u = 1; u <= n && !ciclo; u++) {
            if (!visitado[u]) ciclo = dfs(u, -1);
        }

        cout << (ciclo ? "Inseguro" : "Seguro") << "\n";
    }

    return 0;
}
```

Arquivos: `code/beecrowd/2357/sol.cpp` · rodar com `make test X=2357` dentro de `code/beecrowd/`.

Testado localmente com o exemplo do enunciado (`make test` deu OK) e com um caso extra de aresta repetida (`3 2 / 1 2 / 1 2`, deu `Inseguro`). O exemplo veio de um espelho do enunciado. Não submetido ao juiz.

## Para fixar

1. Troque o id da aresta pelo vértice pai e ache a entrada que quebra a solução.
2. Recupere o ciclo encontrado usando o vetor de pais (CSES 1669 · Round Trip, nos extras da fase 2).
3. Próxima: [[1610 - Dudu Faz Serviço]], a versão dirigida.
