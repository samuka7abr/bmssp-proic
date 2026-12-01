# Módulo 05 · BFS em espaço de estados

No módulo 03 o vértice ainda era um lugar (uma célula). Aqui o vértice vira uma **situação**: um número, a configuração de um tabuleiro, um par (posição, algo que você carrega). Aresta é "uma jogada leva de uma situação a outra". A pergunta "qual o menor número de jogadas?" é distância num grafo que você nunca desenha.

## 1. A receita

1. **Defina o estado.** Tudo o que você precisa saber para decidir as próximas jogadas, e nada além disso.
2. **Defina as transições.** Dado um estado, liste os estados alcançáveis em uma jogada.
3. **Conte os estados.** Isso decide se BFS é viável e qual estrutura usar para `dist`.
4. **Codifique o estado** num índice (vetor) ou numa chave (`map`/`unordered_map`).
5. Rode a BFS do [[02 - BFS classica]].

O passo 3 é o que separa quem resolve de quem toma TLE. Se o espaço tem 10⁶ estados com 4 transições cada, cabe. Se tem 10¹², não cabe, e você precisa de outra ideia.

## 2. O Lucchesi já fazia isso (cap. II, exercícios 17, 18 e 20, p. 45-46)

Estes exercícios são o melhor ponto de conexão entre a teoria e este módulo.

- **Ex. 17-18. Distância par e ímpar.** A distância par de u a v é o menor comprimento de um passeio **de comprimento par** de u a v. O exercício pede para definir uma sequência (P₀, I₀), (P₁, I₁), ... análoga ao Teorema 3. A leitura de programador: crie o grafo cujo vértice é o par **(v, paridade)**, com aresta (x, p) → (y, 1−p) para cada aresta xy. A distância par de u a v é a distância de (u, 0) a (v, 0) nesse grafo novo. Isso é BFS em espaço de estados com estado = (vértice, bit).
- **Ex. 19.** Usa o mesmo grafo para calcular a cintura ímpar.
- **Ex. 20. Distância alternada.** Dado um conjunto t de arestas, um passeio é alternado quando suas arestas alternam entre t e fora de t. O exercício pede a sequência de camadas para a "distância alternada". Mesma ideia: estado = (vértice, tipo da última aresta usada). É a base dos caminhos aumentantes do cap. III (emparelhamentos).

Resolva o 18 no papel e depois escreva o código. Você vai perceber que não precisou de teoria nova, só de um estado maior.

## 3. Formas de codificar o estado

| Estado | Codificação | Exemplo |
|---|---|---|
| Número até N (N ≤ ~10⁷) | o próprio número como índice de `vector<int> dist(N+1, -1)` | [[1550 - Inversao]], [[1897 - Jogo Esperto]] |
| (vértice, bit) | `id = 2*v + bit` | Lucchesi ex. 18 |
| Combinação de dígitos/posições pequena | inteiro na base certa | [[1910 - Ajude Clotilde]] |
| Permutação | `string` + `unordered_map<string,int>`, ou ranking de permutação | [[2032 - Jogo dos Oito]] |

## 4. Quanto vale cada estado: o 8-puzzle

O tabuleiro 3×3 tem 9! = 362 880 configurações. Mas só **metade** é alcançável a partir de uma configuração qualquer: cada jogada preserva a paridade do número de inversões da permutação (lida em ordem, ignorando o espaço vazio). Então dá para saber se há solução **antes** de rodar a BFS, e a BFS visita no máximo 181 440 estados. Isso é uma propriedade invariante do grafo de estados: ele tem exatamente duas componentes conexas. Ver [[2032 - Jogo dos Oito]] e compare com a definição de componente no [[07 - Componentes, flood fill e diametro]].

## 5. Estados proibidos e limites

- **Proibidos** ([[1910 - Ajude Clotilde]]): marque-os como visitados antes de começar. Assim a BFS nunca entra neles, sem nenhum `if` extra.
- **Limite superior**: quando a operação pode aumentar o número sem limite (somar 1, dobrar), você precisa de um teto. Pergunte: "um caminho ótimo pode passar por um número maior que X?". Se você não consegue provar um teto, o vetor `dist` não tem tamanho definido.
- **Reset entre casos**: se há muitos casos e o espaço de estados é fixo (não depende da entrada), às vezes compensa rodar a BFS **uma vez**, a partir do destino, e responder cada caso em O(1). Pense se isso vale no [[2032 - Jogo dos Oito]].

## 6. Esqueleto

```cpp
int bfs(int origem, int destino) {
    vector<int> dist(MAXS, -1);
    queue<int> fila;
    dist[origem] = 0;
    fila.push(origem);
    while (!fila.empty()) {
        int u = fila.front();
        fila.pop();
        if (u == destino) return dist[u];
        for (int v : vizinhos(u)) {
            if (v < 0 || v >= MAXS || dist[v] != -1) continue;
            dist[v] = dist[u] + 1;
            fila.push(v);
        }
    }
    return -1;
}
```

Toda a criatividade está em `vizinhos(u)`.

## Questões deste módulo, em ordem

1. [[1550 - Inversao]]: estado = número, transições "+1" e "inverter dígitos"
2. [[1897 - Jogo Esperto]]: estado = número, outras operações
3. [[1910 - Ajude Clotilde]]: estado = número/canal, com proibidos
4. [[2032 - Jogo dos Oito]]: estado = permutação, invariante de paridade

## Leitura deste módulo

- Lucchesi, cap. II, exercícios 17, 18, 19 e 20 (p. 45-46)
- Cormen, seção 22.2: a prova do Teorema 22.5 não supõe nada sobre o que é um vértice
- Materiais sobre 8-puzzle e state-space search em [[Fontes e materiais]]
