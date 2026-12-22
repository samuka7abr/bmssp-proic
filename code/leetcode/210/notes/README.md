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

# LC 210 - Course Schedule II

> **Técnica:** ordenação topológica por pós-ordem invertida e DFS de 3 cores · **Trilha DFS:** fase 3 · **Enunciado:** [LeetCode 210](https://leetcode.com/problems/course-schedule-ii/)

## O problema em uma frase

Dada uma lista de pré-requisitos, devolva uma ordem em que seja possível cursar todas as disciplinas, ou um vetor vazio se houver ciclo.

## Modelando como grafo

- Cada curso é um vértice, numerado de 0 a N − 1.
- O par `[a, b]` cria o arco dirigido b → a, pois b precisa vir antes de a.
- A lista de adjacência de um curso guarda os cursos que dependem dele.

## Por que essa técnica (e não outra)

A DFS já registra quando termina de explorar cada curso. Num DAG, quando a DFS termina um curso u, todo vizinho v de u já terminou. Assim, para cada arco u → v, v aparece antes de u na pós-ordem. Inverter a lista põe u antes de v, como exige o pré-requisito.

Com três cores, a busca também detecta ciclos. Branco é um curso ainda por visitar. Cinza está na pilha de recursão. Preto já terminou. Um arco de u para um cinza v fecha um ciclo porque a pilha já contém o caminho de v até u.

## O algoritmo passo a passo

1. Monte a lista de adjacência e comece com todos os cursos brancos.
2. Percorra os cursos de 0 a N − 1 e chame a DFS de cada branco.
3. Ao entrar em u, pinte-o de cinza. Para cada vizinho v, visite um branco e pule um preto. Se v for cinza, sinalize o ciclo até `findOrder`, que devolve um vetor vazio.
4. Ao sair de u, pinte-o de preto e acrescente-o à ordem. Se todas as buscas terminarem sem ciclo, inverta a ordem.

**Rastreio do exemplo 2.** Os arcos são 0 → 1, 0 → 2, 1 → 3 e 2 → 3. A DFS começa em 0 e desce por 1 até 3. Termina 3 e depois 1, formando `[3, 1]`. De volta ao 0, desce para 2. O 3 já está preto, então a DFS termina 2 e por último 0. A pós-ordem `[3, 1, 2, 0]` vira `[0, 2, 1, 3]` quando invertida.

## Complexidade

O(N + M) de tempo e espaço, com N cursos e M pré-requisitos. A lista de adjacência ocupa O(N + M), e a pilha da DFS pode chegar a N chamadas.

## Armadilhas

- Leia `[a, b]` como b → a. Nesse sentido, esquecer de inverter a pós-ordem deixa os pré-requisitos depois dos cursos que dependem deles.
- No exemplo 2, o arco 2 → 3 chega a um vértice preto. Só um arco para cinza fecha um ciclo na pilha atual.
- Percorra todos os cursos. Um curso isolado também entra na resposta, e um ciclo pode estar em outra componente.
- O driver local lê `n m` e depois m pares `a b` por caso, até o fim da entrada. Imprime os cursos separados por espaços e usa `[]` para um vetor vazio.
- Para o `make test`, a saída é determinística porque o laço externo percorre os cursos em ordem crescente e a DFS percorre os vizinhos na ordem dos pares da entrada. O LeetCode aceita qualquer ordem válida.

## Código

```cpp
#include <bits/stdc++.h>
using namespace std;

const int BRANCO = 0, CINZA = 1, PRETO = 2;

class Solution {
    vector<vector<int>> adj;
    vector<int> cor, ordem;

    // true se achou ciclo
    bool dfs(int u) {
        cor[u] = CINZA;

        for (int v : adj[u]) {
            if (cor[v] == CINZA) return true;
            if (cor[v] == BRANCO && dfs(v)) return true;
        }

        cor[u] = PRETO;
        ordem.push_back(u);
        return false;
    }

public:
    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
        int n = numCourses;
        adj.assign(n, {});
        cor.assign(n, BRANCO);
        ordem.clear();

        for (const auto& par : prerequisites)
            adj[par[1]].push_back(par[0]);

        for (int u = 0; u < n; u++) {
            if (cor[u] == BRANCO && dfs(u)) return {};
        }

        reverse(ordem.begin(), ordem.end());
        return ordem;
    }
};

// ---- driver local, não submeter ----
int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int n, m;
    while (cin >> n >> m) {
        vector<vector<int>> pares(m, vector<int>(2));
        for (int i = 0; i < m; i++)
            cin >> pares[i][0] >> pares[i][1];

        Solution sol;
        vector<int> ordem = sol.findOrder(n, pares);
        if (ordem.empty()) cout << "[]";
        for (int i = 0; i < (int)ordem.size(); i++) {
            if (i > 0) cout << " ";
            cout << ordem[i];
        }
        cout << "\n";
    }

    return 0;
}
```

O arquivo `code/leetcode/210/sol.cpp` pode ser testado com `make test X=210` dentro de `code/leetcode/`.

O `make test` passou com os três exemplos oficiais, um ciclo em outra componente, três cursos sem pré-requisitos e um grafo com zero cursos, este último só para teste local. Conferi também todos os grafos dirigidos sem laços de até quatro vértices e dois casos com 2.000 cursos, uma cadeia e um ciclo. A solução não foi submetida ao LeetCode.

## Para fixar

1. Inverta os dois primeiros pares do exemplo 2 na entrada e rastreie a nova ordem.
2. Acrescente o par `[0, 3]` ao exemplo 2 e marque a primeira aresta que encontra um cinza.
3. Explique por que o curso 4 aparece na resposta se for acrescentado ao exemplo 2 sem pré-requisitos.
