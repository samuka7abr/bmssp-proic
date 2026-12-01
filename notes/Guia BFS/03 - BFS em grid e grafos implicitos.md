# Módulo 03 · BFS em grid e grafos implícitos

A maior parte das questões de BFS em maratona não te entrega uma lista de arestas. Ela te entrega um tabuleiro, um mapa ou uma regra de movimento. O grafo existe, mas só na sua cabeça. Este módulo treina a passagem do desenho para o grafo.

## 1. Grafo implícito

Um grafo é **implícito** quando você consegue responder "quais são os vizinhos de x?" com uma regra, sem ter guardado as arestas. O algoritmo de BFS do [[02 - BFS classica]] não muda nada; só a linha `for (int v : adj[u])` é trocada por um laço que **gera** os vizinhos.

Isso tem consequência teórica que vale anotar: o Teorema 3 do Lucchesi (cap. II) fala de Adj(Sₖ₋₁) e não exige que Adj esteja armazenado. Basta poder calcular.

## 2. Anatomia de uma BFS em grid

```cpp
const int dl[4] = {-1, 1, 0, 0};
const int dc[4] = {0, 0, -1, 1};

int L, C;
char grid[1005][1005];
int dist[1005][1005];

int bfs(int li, int ci, int lf, int cf) {
    for (int i = 0; i < L; i++)
        for (int j = 0; j < C; j++) dist[i][j] = -1;

    queue<pair<int, int>> fila;
    dist[li][ci] = 0;
    fila.push({li, ci});
    while (!fila.empty()) {
        auto [l, c] = fila.front();
        fila.pop();
        if (l == lf && c == cf) return dist[l][c];
        for (int k = 0; k < 4; k++) {
            int nl = l + dl[k], nc = c + dc[k];
            if (nl < 0 || nl >= L || nc < 0 || nc >= C) continue;
            if (grid[nl][nc] == '#' || dist[nl][nc] != -1) continue;
            dist[nl][nc] = dist[l][c] + 1;
            fila.push({nl, nc});
        }
    }
    return -1;
}
```

Repare nas três checagens, sempre nesta ordem: **dentro do grid**, **célula livre**, **ainda não visitada**. Inverter a ordem lê memória fora do vetor.

Tamanho do grafo: V = L·C, e cada vértice tem no máximo 4 arestas, então E ≤ 4·L·C e a BFS custa O(L·C).

## 3. Trocando a regra de movimento

O grafo é definido pelos vetores de direção. Mudar os vetores muda o grafo inteiro:

| Peça / regra | dl, dc | Questão |
|---|---|---|
| 4 vizinhos (cima, baixo, esquerda, direita) | `{-1,1,0,0}`, `{0,0,-1,1}` | [[1905 - Policia e Ladrao]] |
| Rei (8 vizinhos) | todas as combinações de −1, 0, 1 menos (0,0) | flood fill com diagonal |
| Cavalo | `{1,1,-1,-1,2,2,-2,-2}`, `{2,-2,2,-2,1,-1,1,-1}` | [[1100 - Movimentos do Cavalo]] |
| Cavalo em 3D | permutações de (±1, ±2, 0) nas 3 coordenadas, 24 movimentos | [[1952 - O Cavalo no Xadrez 3D]] |

Exercício: escreva os 24 movimentos do cavalo 3D à mão antes de olhar a solução. Se você contar 48, contou (0, 0, 0) ou repetiu sinais.

## 4. Quando o grafo tem grau de saída 1

Em [[1855 - Mapa do Meistre]] cada célula tem uma seta, então cada vértice tem **exatamente uma aresta de saída**. Isso é um grafo funcional: a partir de qualquer ponto, o caminho é único e, num conjunto finito, ou chega num destino ou entra num ciclo. Você não precisa de fila, só de um vetor de visitados: se pisar duas vezes no mesmo **estado**, está num ciclo. Cuidado com o que é o estado: numa célula `.` a direção que você traz importa, então o vértice certo é (célula, direção). A nota da questão discute isso. É o mesmo raciocínio do item (ii) do Teorema 3 do Lucchesi, de que o processo termina em menos de |V| passos porque cada passo gasta um vértice novo.

## 5. Converter (linha, coluna) para um inteiro

Às vezes é mais simples trabalhar com um índice só: `id = l * C + c`, e de volta `l = id / C`, `c = id % C`. Em 3D, `id = (z * L + l) * C + c`. Isso deixa você reaproveitar o `bfs(int origem)` do módulo 02 sem mudar nada, com `dist` unidimensional.

## 6. Armadilhas

- **Linhas e colunas trocadas.** Notação de xadrez é (coluna, linha): em "e2", 'e' é coluna. Ver [[1100 - Movimentos do Cavalo]].
- **Origem igual ao destino.** A resposta é 0, e o código deve devolver isso sem entrar no laço por acidente.
- **Grid lido com `cin >> char`** pula espaços. Se o mapa tem espaços significativos, use `getline`.
- **Memória.** Um `int dist[1000][1000]` são 4 MB; ok. Um `int dist[3000][3000]` são 36 MB; verifique o limite.

## Questões deste módulo, em ordem de dificuldade

1. [[1100 - Movimentos do Cavalo]]: BFS em tabuleiro 8×8 com movimento de cavalo
2. [[1905 - Policia e Ladrao]]: alcançabilidade pura em grid 5×5
3. [[1952 - O Cavalo no Xadrez 3D]]: mesma ideia do 1100, uma dimensão a mais
4. [[1855 - Mapa do Meistre]]: grau de saída 1, detecção de ciclo

## Leitura deste módulo

- Cormen, seção 22.2 (3ª ed.): o algoritmo é o mesmo; o exercício aqui é aplicar sem `adj`
- Lucchesi, cap. II, Teorema 3: releia pensando em Adj como função
- Grids e flood fill no USACO Guide e no CP Handbook, ver [[Fontes e materiais]]
