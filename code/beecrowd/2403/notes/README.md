---
type: resource
tags:
  - grafos
  - pesquisa
  - faculdade
  - idp
  - dfs
  - beecrowd
created: 2026-12-22
updated: 2026-12-22
related:
  - "[[Guia DFS]]"
  - "[[Trilha de questoes DFS]]"
---

# 2403 - Escalonamento Ótimo

> **Técnica:** ordenação topológica lexicograficamente mínima (Kahn com min-heap) · **Trilha DFS:** fase 3 · **Enunciado:** [beecrowd 2403](https://judge.beecrowd.com/pt/problems/view/2403)

## O problema em uma frase

Dadas N tarefas (0 a N−1) e M dependências "A antes de B", imprima a ordem de execução lexicograficamente menor, uma tarefa por linha, ou `*` se não existir ordem.

O enunciado veio do espelho [osouza/questions_beecrowd_neps](https://huggingface.co/datasets/osouza/questions_beecrowd_neps) no HuggingFace (id 2403). O problema é da OBI 2011, fase 2, nível 2.

## Modelando como grafo

- **Vértice:** cada tarefa, de 0 a N−1 (N até 50000).
- **Arco:** A → B para cada linha `A B` (A termina antes de B começar). Até 200000.
- **Explícito ou implícito:** explícito, lista de adjacência e um vetor com o grau de entrada.

Uma ordem válida é uma ordenação topológica, e ela existe se e só se o grafo não tem ciclo. "Tarefa de índice menor tem mais prioridade" quer dizer: entre todas as ordenações topológicas, a menor em ordem lexicográfica.

## Por que essa técnica (e não outra)

A menor ordem lexicográfica é gulosa: em cada posição, coloque a menor tarefa que já pode rodar, ou seja, que tem grau de entrada 0 entre as que sobraram. Qualquer outra escolha deixa um número maior naquela posição. O algoritmo de Kahn faz exatamente isso se a fila de disponíveis for um min-heap.

**Por que a DFS não serve aqui.** A pós-ordem invertida dá *uma* ordenação topológica, mas não escolhe qual. A DFS segue um ramo até o fim antes de voltar, e não consegue intercalar, no meio de um ramo, uma tarefa menor que acabou de ser liberada por outro.

- DFS em ordem crescente, com o arco 2 → 0 e as tarefas 0, 1, 2: termina 0, depois 1, depois 2, e a pós-ordem invertida é `2 1 0`. O certo é `1 2 0`.
- DFS em ordem decrescente (vértices e vizinhos) acerta esse caso, mas falha com N = 6 e arcos 4→1, 0→2, 3→1, 4→5, 4→0. Ela dá `3 4 0 2 1 5`, e o certo é `3 4 0 1 2 5`: depois do 0, a tarefa 1 já está livre, mas o 2 está preso ao ramo do 0 e sai antes dela.

A DFS de 3 cores ainda detectaria o ciclo, mas o Kahn já faz isso de graça, então não precisa das duas.

## O algoritmo passo a passo

1. Leia os arcos, montando `adj` e somando 1 em `grau[B]`.
2. Coloque no min-heap todas as tarefas com grau 0.
3. Tire a menor, anote na ordem e diminua o grau dos vizinhos. Quem chegar a 0 entra no heap.
4. Se a ordem ficou com menos de N tarefas, há ciclo: imprima só `*`. Senão imprima a ordem.

**Rastreio do exemplo 1** (N = 3, arco 2 → 0): graus = [1, 0, 0]. Heap = {1, 2}. Sai 1, sem vizinhos. Sai 2, o grau de 0 vai a zero e ele entra. Sai 0. Ordem: `1 2 0`.

**Exemplo 2** (0 → 1 e 1 → 0): os dois têm grau 1, o heap começa vazio, a ordem fica com 0 < 2 tarefas. Resposta `*`.

## Complexidade

O((N + M) log N): cada tarefa entra e sai do heap uma vez, e cada arco é olhado uma vez. Memória O(N + M).

## Armadilhas

- Usar fila comum no Kahn: dá uma ordem válida, mas não a menor.
- `priority_queue` é max-heap por padrão, precisa do `greater<int>`.
- Imprimir a ordem durante o Kahn: se houver ciclo mais adiante, a saída teria números antes do `*`. Guarde tudo e imprima no fim.
- A linha `A B` é arco de A para B, mesmo o texto falando em "B depende de A". Inverter troca a resposta.
- Arco repetido não atrapalha: soma 2 no grau e é descontado 2 vezes. Laço `A A` é ciclo.
- N = 0: não há nada para imprimir.

## Código

```cpp
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 50001;

vector<int> adj[MAXN];
int grau[MAXN]; // quantas tarefas ainda faltam antes de cada uma

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int n, m;
    cin >> n >> m;

    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        grau[b]++;
    }

    // min-heap: entre as tarefas liberadas sai a de menor indice
    priority_queue<int, vector<int>, greater<int>> livres;
    for (int u = 0; u < n; u++) {
        if (grau[u] == 0) livres.push(u);
    }

    vector<int> ordem;
    while (!livres.empty()) {
        int u = livres.top();
        livres.pop();
        ordem.push_back(u);

        for (int v : adj[u]) {
            grau[v]--;
            if (grau[v] == 0) livres.push(v);
        }
    }

    // quem esta num ciclo (ou depende dele) nunca chega a grau 0
    if ((int)ordem.size() < n) {
        cout << "*\n";
    } else {
        for (int u : ordem) cout << u << "\n";
    }

    return 0;
}
```

Arquivos: `code/beecrowd/2403/sol.cpp` · rodar com `make test X=2403` dentro de `code/beecrowd/`.

Testado localmente com o primeiro exemplo do enunciado (`make test` deu OK), com o segundo exemplo (`*`), com casos de borda (N = 0, laço, arco repetido, sem arcos), com 3000 grafos aleatórios pequenos comparados com força bruta por permutações e com entradas no limite de tamanho. Não submetido ao juiz.

## Para fixar

1. Troque o min-heap por `queue` e ache uma entrada em que a saída muda.
2. Faça o rastreio do contraexemplo de 6 tarefas com o Kahn e com a DFS decrescente.
3. Próxima: 1792 · Ataque Programado, topológica em que a escolha gulosa olha outro critério.
