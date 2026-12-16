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

# 1610 - Dudu Faz Serviço

> **Técnica:** detecção de ciclo em grafo dirigido (3 cores) · **Trilha DFS:** fase 2, questão 8 ★ · **Enunciado:** [beecrowd 1610](https://judge.beecrowd.com/pt/problems/view/1610)

## O problema em uma frase

Dados N documentos e M dependências "A depende de B", diga se existe um ciclo de dependências (`SIM`) ou não (`NAO`).

## Modelando como grafo

- **Vértice:** cada documento, de 1 a N (até 10⁴).
- **Arco:** A → B para cada dependência. Dirigido.
- **Explícito ou implícito:** explícito, lista de adjacência.

## Por que essa técnica (e não outra)

Em grafo dirigido, a regra do não dirigido ("chegou num visitado que não é o pai") dá falso positivo. Com arcos 1 → 2, 1 → 3 e 3 → 2, a DFS visita 2 a partir de 1, termina, e depois chega em 2 de novo vindo de 3. O 2 está visitado, mas não há ciclo.

A correção são as três cores:
- **branco:** ainda não visitado;
- **cinza:** a DFS entrou nele e ainda não saiu, ou seja, está na pilha de recursão;
- **preto:** a DFS já terminou ele e tudo o que ele alcança.

Um arco u → v com v cinza significa que v é ancestral de u na pilha atual: existe caminho v ⇝ u e agora u → v, um ciclo. Um arco para um preto é inofensivo, porque tudo abaixo do preto já foi explorado sem ciclo.

## O algoritmo passo a passo

1. Pinte todos de branco e leia os arcos A → B.
2. Para cada vértice branco, rode a DFS.
3. Na DFS de u: pinte u de cinza; para cada v em `adj[u]`, se v é cinza há ciclo, se v é branco desça nele; no fim pinte u de preto.

**Rastreio do caso 3** (arcos 2→3, 3→4, 4→2, 1→3): dfs(1) pinta 1 de cinza e desce para 3 (cinza), que desce para 4 (cinza). O arco 4 → 2 leva a um branco: 2 fica cinza e o arco 2 → 3 chega num cinza. Ciclo 3 → 4 → 2 → 3.

**Caso 2** (1 → 2 e 2 → 1): dfs(1) pinta 1 de cinza, desce para 2, e o arco 2 → 1 chega num cinza. Ciclo de tamanho 2.

## Complexidade

O(N + M) por caso.

## Armadilhas

- Usar só visitado/não visitado: o exemplo com 1 → 2, 1 → 3, 3 → 2 responderia `SIM` errado.
- Esquecer de pintar de preto ao sair: o vértice fica cinza para sempre e gera falso positivo.
- Saída sem til: `NAO`.
- Com N até 10⁴, a recursão chega a 10⁴ níveis, o que cabe na pilha padrão.

## Código

```cpp
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 10001;
const int BRANCO = 0, CINZA = 1, PRETO = 2;

vector<int> adj[MAXN];
int cor[MAXN];

// true se existe ciclo alcancavel a partir de u.
// cinza = esta na pilha de recursao agora; chegar num cinza fecha um ciclo
bool dfs(int u){
    cor[u] = CINZA;

    for (int v : adj[u]) {
        if (cor[v] == CINZA) return true;
        if (cor[v] == BRANCO && dfs(v)) return true;
    }

    cor[u] = PRETO;
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int t;
    cin >> t;

    while (t--) {
        int n, m;
        cin >> n >> m;

        for (int i = 1; i <= n; i++) {
            adj[i].clear();
            cor[i] = BRANCO;
        }

        for (int i = 0; i < m; i++) {
            int a, b;
            cin >> a >> b;
            adj[a].push_back(b);
        }

        bool ciclo = false;
        for (int u = 1; u <= n && !ciclo; u++) {
            if (cor[u] == BRANCO) ciclo = dfs(u);
        }

        cout << (ciclo ? "SIM" : "NAO") << "\n";
    }

    return 0;
}
```

Arquivos: `code/beecrowd/1610/sol.cpp` · rodar com `make test X=1610` dentro de `code/beecrowd/`.

Testado localmente com o exemplo do enunciado (`make test` deu OK); não submetido ao juiz. O exemplo veio de espelhos do enunciado.

## Para fixar

1. Faça o rastreio de 1 → 2, 1 → 3, 3 → 2 e veja o 2 já estar preto quando 3 chega nele.
2. Guarde a ordem em que os vértices ficam pretos. Invertida, ela é uma ordenação topológica (fase 3, LC 210).
3. Imprima o ciclo encontrado (CSES 1678 · Round Trip II).
