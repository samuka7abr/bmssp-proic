# Módulo 01 · Grafos e representação

Antes de qualquer BFS, você precisa olhar para um enunciado e responder duas perguntas: **quem são os vértices** e **quem são as arestas**. O resto do guia inteiro é variação disso. Este módulo fixa o vocabulário dos livros e mostra como o grafo vira estrutura de dados.

## 1. O que os livros chamam de grafo

**Lucchesi (cap. I, seção 1, p. 1-2).** Grafo é uma tripla (VG, aG, ψG): vértices, arestas e uma função de incidência que associa cada aresta a um par **não ordenado** de vértices, não necessariamente distintos. Repare que isso já admite laços e arestas paralelas, ou seja, ele trabalha com multigrafo desde o começo. "Simples" é o caso particular sem laço e sem paralela. A figura 1 da p. 2 mostra o grafo Z com a tabela de ψ, vale olhar.

**Diestel (seção 1.1).** Ele faz o contrário: grafo é um par G = (V, E) com E ⊆ [V]², então por padrão é simples, e multigrafos só aparecem na seção 1.10 ("Other notions of graphs"), junto com grafos direcionados.

Para programação competitiva, a diferença importa menos do que parece. O que importa:

| Pergunta | Por que muda o código |
|---|---|
| Direcionado ou não? | Não direcionado: inserir `adj[u].push_back(v)` **e** `adj[v].push_back(u)` |
| Tem peso? Pesos iguais? | Pesos todos iguais → BFS. Pesos 0/1 → BFS 0-1. Pesos quaisquer não negativos → Dijkstra |
| Paralelas e laços? | Para BFS não atrapalham; para contagem de arestas, sim |
| O grafo é dado ou implícito? | Implícito (grid, tabuleiro, estados) → você gera os vizinhos na hora, não monta `adj` |

## 2. Vocabulário mínimo (com a notação de cada livro)

- **Passeio, trilha, caminho.** Lucchesi separa os três (cap. I): passeio pode repetir tudo, trilha não repete aresta, caminho não repete vértice. Diestel usa *walk*, *trail* e *path* (1.3). BFS sempre devolve caminho, porque nunca revisita vértice.
- **Distância.** d(u, v) = comprimento do menor caminho de u a v; infinito se não houver (Diestel 1.3, Lucchesi cap. II p. 27). Na prática, "infinito" vira `-1` ou `1e9` no vetor `dist`.
- **Componente.** Subgrafo conexo maximal (Diestel 1.4, Lucchesi cap. II Teorema 2). Flood fill = achar componentes.
- **Diâmetro e raio.** diam(G) é a maior distância entre dois vértices; rad(G) = min sobre x de max sobre y de d(x, y), e vale rad ≤ diam ≤ 2·rad (Diestel 1.3). Volta no [[07 - Componentes, flood fill e diametro]].
- **Bipartido.** Lucchesi chama de biparticionável (cap. I); Diestel prova na Proposição 1.6.1 que é bipartido sse não tem ciclo ímpar. A prova dele usa a paridade do caminho da raiz numa árvore geradora, que é exatamente o que uma BFS colorindo por camada faz.

## 3. Representações

Seja n = |V| e m = |E|.

| Representação | Memória | Testar se uv é aresta | Listar vizinhos de u | Quando usar |
|---|---|---|---|---|
| Matriz de adjacência | O(n²) | O(1) | O(n) | n pequeno (até ~5000) ou Floyd-Warshall |
| Lista de adjacência | O(n + m) | O(grau) | O(grau) | Padrão para BFS, DFS e Dijkstra |
| Lista de arestas | O(m) | O(m) | O(m) | Kruskal, Bellman-Ford |
| Implícita | O(1) para o grafo, O(n) para `dist` | regra do enunciado | gerar na hora | Grids, tabuleiros, quebra-cabeças |

O Cormen (seção 22.1 na 3ª edição, 20.1 na 4ª) faz essa comparação com cuidado e mostra por que BFS em lista custa O(V + E) e em matriz custa O(V²). Faça o exercício de lá que pede o grafo transposto nas duas representações: ele treina o reflexo de pensar nas duas.

### Lista de adjacência no estilo do repositório

```cpp
#include <bits/stdc++.h>
using namespace std;

const int maxn = 1e5 + 5;
vector<int> adj[maxn];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    cin >> n >> m;
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
}
```

### Grafo implícito em grid

Aqui não existe `adj`. Os vizinhos de (l, c) são gerados pelos vetores de direção:

```cpp
const int dl[4] = {-1, 1, 0, 0};
const int dc[4] = {0, 0, -1, 1};

for (int k = 0; k < 4; k++) {
    int nl = l + dl[k], nc = c + dc[k];
    if (nl < 0 || nl >= L || nc < 0 || nc >= C) continue;
    if (grid[nl][nc] == '#') continue;
    // (nl, nc) é vizinho de (l, c)
}
```

Trocando os vetores de direção você troca o grafo: 8 direções para o rei, os 8 saltos em L do cavalo em [[1100 - Movimentos do Cavalo]], 3 coordenadas em [[1952 - O Cavalo no Xadrez 3D]].

## 4. Exercício de modelagem

Antes de seguir para o [[02 - BFS classica]], pegue cada questão da [[Trilha de questoes]] e, sem resolver, escreva numa linha: "vértice = ..., aresta = ..., peso = ...". Se em alguma você não souber responder, é ela que você deve ler primeiro. Três exemplos:

- [[1100 - Movimentos do Cavalo]]: vértice = casa do tabuleiro (64), aresta = salto de cavalo, peso 1.
- [[2032 - Jogo dos Oito]]: vértice = configuração do tabuleiro (9!/2 alcançáveis), aresta = deslizar uma peça, peso 1.
- [[1148 - Paises em Guerra]]: vértice = cidade, aresta direcionada = acordo de envio com peso h, que vira 0 quando uma cidade alcança a outra e vice-versa (as duas são do mesmo país, ou seja, da mesma componente fortemente conexa).

## Leitura deste módulo

- Lucchesi, cap. I, seção 1 (p. 1-7) e minhas notas em [[Lucchesi cap I - Grafos]]
- Diestel, seções 1.1, 1.3, 1.4 e 1.10
- Cormen, seção 22.1 (3ª ed.) / 20.1 (4ª ed.)
- Materiais extras em [[Fontes e materiais]]
