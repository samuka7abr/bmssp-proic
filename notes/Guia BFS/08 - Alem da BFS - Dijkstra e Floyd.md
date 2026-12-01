# Módulo 08 · Além da BFS: Dijkstra e Floyd

As três questões da lista A (1123, 1148, 1655) têm pesos arbitrários, e aí a BFS não serve mais. Este módulo mostra que o Dijkstra é a continuação natural da BFS e do 0-1, e é a porta para o tema de pesquisa do [[PROIC]].

## 1. De onde vem o Dijkstra

Releia a seção 3 do [[06 - BFS 0-1]]: o deque funciona porque mantém os vértices ordenados por distância e só existem dois valores possíveis. Com pesos arbitrários existem muitos valores possíveis, então o deque vira uma **fila de prioridade**. Pronto, isso é o Dijkstra.

O **Ex. 14 do cap. II do Lucchesi** (p. 45) pede para generalizar o Teorema 3 para pesos reais não negativos, e as notas do capítulo (p. 48) creditam a solução ao algoritmo de Dijkstra (1959). Tente fazer o exercício antes de ler o Cormen: a pergunta é "qual é o análogo de Sₖ quando as distâncias não são inteiras?". A resposta é que, em vez de camadas, você fixa **um vértice por vez**, o de menor distância provisória, e prova que essa distância já é a final.

## 2. Dijkstra (Cormen, seção 24.3 na 3ª ed. / 22.3 na 4ª ed.)

Leia o **Teorema 24.6** (correção do Dijkstra): quando u é retirado do heap, u.d = δ(s, u). A prova usa a propriedade de subcaminho ótimo e a hipótese de pesos **não negativos**. Encontre na prova o ponto exato onde um peso negativo quebraria tudo; isso explica por que existe o Bellman-Ford.

```cpp
const long long inf = 1e18;
vector<pair<int, int>> adj[maxn];   // (vizinho, peso)
long long dist[maxn];

void dijkstra(int origem, int n) {
    for (int i = 0; i < n; i++) dist[i] = inf;
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;
    dist[origem] = 0;
    pq.push({0, origem});
    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d > dist[u]) continue;
        for (auto [v, w] : adj[u]) {
            if (dist[u] + w >= dist[v]) continue;
            dist[v] = dist[u] + w;
            pq.push({dist[v], v});
        }
    }
}
```

A linha `if (d > dist[u]) continue;` descarta entradas velhas do heap. É o mesmo fenômeno do 0-1 BFS: um vértice pode entrar mais de uma vez. Custo O((V + E) log V).

**Tabela de decisão:**

| Pesos | Algoritmo | Custo |
|---|---|---|
| todos iguais | BFS | O(V + E) |
| 0 ou 1 | BFS 0-1 | O(V + E) |
| inteiros pequenos 0..k | Dial (k+1 filas) | O(V·k + E) |
| não negativos | Dijkstra | O((V + E) log V) |
| com negativos, sem ciclo negativo | Bellman-Ford | O(V·E) |
| todos os pares, V ≤ ~400 | Floyd-Warshall | O(V³) |

## 3. Floyd-Warshall (Cormen, seção 25.2 na 3ª ed. / 23.2 na 4ª ed.)

Quando a pergunta é "distância entre **todos** os pares" e V é pequeno, Floyd é três laços:

```cpp
for (int k = 0; k < n; k++)
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
```

O invariante: depois da iteração k, d[i][j] é o menor caminho de i a j que usa como vértices **internos** só os de índice ≤ k. Por isso o k tem de ser o laço de fora. Troque a ordem e teste num grafo pequeno para ver quebrar.

## 4. Modificando a operação: caminho multiplicativo

Em [[1655 - 106 Milhas Para Chicago]] cada aresta tem uma probabilidade p ∈ [0, 1] de passar sem ser pego, e a pergunta é o caminho que **maximiza o produto**. Dois jeitos de ver:

- **Trocar (min, +) por (max, ×).** Floyd e Dijkstra continuam corretos, porque multiplicar por um número em [0, 1] nunca aumenta o valor: é o análogo de "peso não negativo nunca diminui a distância".
- **Logaritmo.** max Π pᵢ = max Σ log pᵢ = min Σ (−log pᵢ), e −log p ≥ 0 para p ∈ (0, 1]. Vira Dijkstra comum com pesos não negativos.

A pergunta que você deve se fazer em qualquer variação: **a operação de combinar caminhos é monótona?** Se sim, Dijkstra/Floyd se adaptam.

## 5. Restrições no caminho

- [[1123 - Desvio de Rota]]: existe uma rota de serviço que precisa ser seguida a partir do momento em que você entra nela. Modele isso mudando as arestas (removendo as saídas proibidas das cidades da rota) e rode Dijkstra no grafo modificado. É a mesma ideia do [[05 - BFS em espaco de estados]]: o grafo certo não é o grafo dado.
- [[1148 - Paises em Guerra]]: se X alcança Y **e** Y alcança X (por qualquer caminho), eles são do mesmo país e o custo entre eles passa a 0. A solução roda Floyd uma vez só para descobrir a alcançabilidade, zera os pares mutuamente alcançáveis e roda Floyd de novo. É o espírito do [[06 - BFS 0-1]] (arestas de custo 0 dentro de um bloco), com os demais pesos arbitrários, e também da contração do Diestel (seção 1.7): cada país pode ser visto como um único vértice.

## 6. Para onde isso leva: o tema do PROIC

O título do [[PROIC]] é análise comparativa de algoritmos avançados para menor caminho, e o repositório de referência se chama `bmssp-proic`. O BMSSP (*bounded multi-source shortest path*) é a sub-rotina central do algoritmo de Duan, Mao, Mao, Shu e Yin (2025), que quebra a "barreira da ordenação" do Dijkstra para caminhos mínimos de fonte única em grafos direcionados. Repare que os ingredientes deste guia estão todos lá: **várias fontes** ([[04 - BFS multi-fonte]]), **limite de distância** e processamento por **camadas/faixas** de distância (o Sₖ do Lucchesi) em vez de um heap global. Estude este módulo pensando nisso.

## Questões deste módulo, em ordem

1. [[1148 - Paises em Guerra]]
2. [[1123 - Desvio de Rota]]
3. [[1655 - 106 Milhas Para Chicago]]

## Leitura deste módulo

- Lucchesi, cap. II, Ex. 14 (p. 45) e notas (p. 48)
- Cormen, seções 24.1-24.3 e 25.2 (3ª ed.) / 22.1-22.3 e 23.2 (4ª ed.)
- Código base em `code/algorithms/dijkstra.cpp` e `code/algorithms/floyd-warshall.cpp`
- Vídeos e notas em [[Fontes e materiais]]
