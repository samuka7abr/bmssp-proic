# Módulo 04 · BFS multi-fonte

A pergunta muda de "qual a distância de **u** até cada vértice?" para "qual a distância do **conjunto S** até cada vértice?", ou seja, d(S, v) = min sobre s ∈ S de d(s, v). Exemplos: tempo até o fogo chegar em cada célula quando há vários focos, tempo até cada pessoa ser contaminada quando há vários infectados, distância de cada célula até a saída mais próxima.

## 1. A solução ingênua e por que ela é lenta

Rodar uma BFS de cada fonte e tirar o mínimo custa |S|·(V + E). Num grid 1000×1000 com metade das células sendo fonte, isso são 5·10⁵ BFS de 10⁶ células. Não passa.

## 2. O truque: um supervértice

Crie um vértice novo **z** e ligue z a todas as fontes com arestas. Agora rode uma BFS normal a partir de z. Todo caminho mínimo de z para v começa com z → s para algum s ∈ S e depois segue um caminho mínimo de s até v, logo:

d(z, v) = 1 + min sobre s ∈ S de d(s, v)

Agora repare no que a BFS faz a partir de z: ela coloca todas as fontes na fila com distância 1, e depois segue normalmente. **Pular o vértice z e enfileirar todas as fontes com distância 0 dá exatamente a mesma execução, só que com tudo deslocado de 1.** Essa é a BFS multi-fonte, e a prova de correção é o Teorema 22.5 do Cormen aplicado ao grafo com z.

Em termos do Lucchesi: é o Teorema 3 com S₀ = S em vez de S₀ = {u}. Releia a prova trocando "{u}" por "S" e veja que nada quebra. Esse é um bom exercício de leitura de demonstração: identificar quais passos usavam o fato de S₀ ter um único vértice (nenhum).

## 3. Código

```cpp
int dist[1005][1005];
queue<pair<int, int>> fila;

void bfs_multi(const vector<pair<int, int>>& fontes) {
    for (int i = 0; i < L; i++)
        for (int j = 0; j < C; j++) dist[i][j] = -1;
    for (auto [l, c] : fontes) {
        dist[l][c] = 0;
        fila.push({l, c});
    }
    while (!fila.empty()) {
        auto [l, c] = fila.front();
        fila.pop();
        for (int k = 0; k < 4; k++) {
            int nl = l + dl[k], nc = c + dc[k];
            if (nl < 0 || nl >= L || nc < 0 || nc >= C) continue;
            if (grid[nl][nc] == '#' || dist[nl][nc] != -1) continue;
            dist[nl][nc] = dist[l][c] + 1;
            fila.push({nl, nc});
        }
    }
}
```

A diferença para o módulo 02 está toda nas quatro linhas antes do `while`. Custo: O(V + E), independente de |S|.

## 4. Variação: corrida contra o fogo

Em [[1883 - Fuga de Ayutthaya]] existem dois agentes se espalhando: o fogo (várias fontes) e a pessoa (uma fonte). O padrão é:

1. BFS multi-fonte do fogo → `tfogo[v]` = instante em que o fogo chega em v.
2. BFS da pessoa, mas só permitindo entrar em v no instante t se `t < tfogo[v]` (ou `≤`, conforme o enunciado; é aqui que mora o erro).
3. A pessoa escapa se alcança a saída (borda, célula marcada etc.) respeitando a restrição.

Por que dá para separar as duas BFS? Porque o fogo não depende da pessoa. Se o fogo reagisse à pessoa, teríamos um jogo e o problema seria outro.

A pergunta que você deve se fazer em toda variação desse tipo: **empate conta como queimado ou como salvo?** Leia o enunciado procurando essa frase antes de escrever o `<` ou o `<=`.

## 5. Ligação com o 0-1 e com o Dijkstra

O supervértice é uma técnica geral, não só de BFS. No [[08 - Alem da BFS - Dijkstra e Floyd]] você vai ver que Dijkstra multi-fonte é a mesma coisa: todas as fontes no heap com distância 0. E no [[06 - BFS 0-1]], as arestas z → s têm custo 0, o que é exatamente o caso que o deque resolve.

## Questões deste módulo

1. [[1583 - Contaminacao]]: multi-fonte direta
2. [[1883 - Fuga de Ayutthaya]]: multi-fonte do fogo + BFS da pessoa com restrição de tempo

## Leitura deste módulo

- Cormen, seção 22.2 (3ª ed.), Teorema 22.5, aplicado ao grafo com supervértice
- Lucchesi, cap. II, Teorema 3, relido com S₀ = S
- Artigos sobre multi-source BFS em [[Fontes e materiais]]
