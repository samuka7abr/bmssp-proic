---
type: resource
tags:
  - grafos
  - pesquisa
  - faculdade
  - idp
  - dfs
  - cses
created: 2026-12-22
updated: 2026-12-22
related:
  - "[[Guia DFS]]"
  - "[[Trilha de questoes DFS]]"
---

# CSES 1681 - Game Routes

> **Técnica:** contagem de caminhos em DAG (DFS + memo) · **Trilha DFS:** fase 3 · **Enunciado:** [CSES 1681](https://cses.fi/problemset/task/1681)

## O problema em uma frase

Um jogo tem n fases (até 10⁵) ligadas por m teletransportes de mão única (até 2·10⁵), sem ciclos; de quantas formas dá para ir da fase 1 até a fase n, módulo 10⁹+7?

## Modelando como grafo

- **Vértice:** cada fase, de 1 a n.
- **Aresta:** cada teletransporte a → b, dirigida.
- **Explícito ou implícito:** explícito, lista de adjacência. O enunciado garante que é um DAG.

## Por que essa técnica (e não outra)

Todo caminho de v até n começa por uma aresta v → filho e depois segue um caminho do filho até n. Então `ways[v] = Σ ways[filho]`, com `ways[n] = 1`. Um vértice sem saída que não é o n vale 0.

Enumerar os caminhos um por um não dá: a quantidade cresce exponencialmente (por isso o módulo). Com memo, cada vértice é calculado uma vez só.

A pós-ordem da DFS já resolve a dependência: `ways[v]` só é fechado depois de todos os filhos. E como não há ciclo, nunca se chega num vértice que ainda está sendo calculado. Não precisa montar a ordem topológica à parte.

**E a recursão?** A profundidade pode chegar a 10⁵ (uma fila 1 → 2 → ... → n). Cada chamada da `dfs` usa pouca memória, e a cadeia de 10⁵ vértices rodou aqui com a pilha padrão de 8 MB. Com a pilha limitada a 1 MB ela dá falha de segmentação. Se o limite de pilha fosse problema, a saída é fazer Kahn e somar na ordem topológica inversa, tudo iterativo.

## O algoritmo passo a passo

1. Leia as arestas e guarde b em `adj[a]`.
2. Inicie `memo` com −1 (ainda não calculado).
3. `dfs(v)`: se v é n, devolva 1; se já está no memo, devolva; senão some `dfs(filho)` com módulo, guarde e devolva.
4. A resposta é `dfs(1)`.

**Rastreio do exemplo** (arestas 1→2, 2→4, 1→3, 3→4, 1→4; `adj[1] = {2, 3, 4}`):

| Chamada | O que acontece | Retorno |
|---|---|---|
| dfs(1) | começa pelo filho 2 | |
| dfs(2) | filho 4 é o destino, devolve 1 | memo[2] = 1 |
| dfs(3) | filho 4 é o destino, devolve 1 | memo[3] = 1 |
| dfs(4) | chamada direta de 1, é o destino | 1 |
| volta em dfs(1) | 1 + 1 + 1 | **3** |

## Complexidade

O(n + m) de tempo e de memória.

## Armadilhas

- Só conta caminho que **termina em n**. Beco sem saída vale 0, não 1.
- Ao chegar em n devolva 1 na hora, não continue pelas arestas que saem dele.
- O −1 é o "não calculado". Usar 0 para isso faria recalcular todo beco sem saída.
- Aplique o módulo a cada soma: `total + dfs(filho)` é no máximo 2·(10⁹+6), que ainda cabe em `int`, por pouco.
- Aresta repetida conta como dois caminhos diferentes (são dois teletransportes).
- O código depende de o grafo ser um DAG. Com ciclo a recursão não termina e estoura a pilha.

## Código

```cpp
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100001;
const int MOD = 1000000007;

int n, m;
vector<int> adj[MAXN];
// memo[v] = numero de caminhos de v ate n, -1 se ainda nao calculou
int memo[MAXN];

// o grafo nao tem ciclo, entao um vertice nunca depende dele mesmo
int dfs(int v){
    if (v == n) return 1;
    if (memo[v] != -1) return memo[v];

    int total = 0;
    for (int filho : adj[v]) {
        total = (total + dfs(filho)) % MOD;
    }

    return memo[v] = total;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> n >> m;
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
    }

    memset(memo, -1, sizeof(memo));

    cout << dfs(1) << "\n";

    return 0;
}
```

Arquivos: `code/cses/1681/sol.cpp` · rodar com `make test X=1681` dentro de `code/cses/`.

Testado localmente com o exemplo do CSES (`make test` deu OK) e com casos extras: n = 1, nenhum caminho, aresta repetida, cadeia de 10⁵ vértices e um grafo denso com cerca de 2·10⁵ arestas. Não submetido ao juiz.

## Para fixar

1. Reescreva com Kahn e compare as respostas num DAG aleatório.
2. Troque a soma por máximo e guarde o sucessor: é o CSES 1680 · Longest Flight Route.
3. Como detectar um ciclo nessa mesma DFS, caso o enunciado não garantisse o DAG? Pense nas três cores.
