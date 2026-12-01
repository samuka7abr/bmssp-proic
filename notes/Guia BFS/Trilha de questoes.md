# Trilha de questões

A planilha original organiza as questões por lista (A, B, C). Aqui elas estão reorganizadas por **técnica**, na ordem em que eu recomendo resolver. A ideia é que cada questão use exatamente uma ideia nova em relação às anteriores.

## Como estudar cada questão

1. **Leia o enunciado e pare.** Antes de pensar em código, escreva numa linha: vértice = ..., aresta = ..., peso = .... Se não conseguir, volte ao [[01 - Grafos e representacao]].
2. **Estime o tamanho.** Quantos vértices no pior caso? Cabe O(V + E)? Cabe O(V²)?
3. **Tente por 30 a 45 minutos** sem olhar a nota da questão.
4. **Leia a nota da questão** (seções "Modelando como grafo" e "Por que essa técnica"). Ainda sem olhar o código.
5. **Implemente.** Use `make test X=<id>` dentro de `code/beecrowd/` para comparar com o exemplo.
6. **Compare com o código da nota.** Anote no fim da nota o que você fez diferente.
7. **Responda o "Para fixar"** da nota. É ali que a técnica vira sua.

Uma semana depois, reimplemente de memória as questões marcadas com ★ na tabela. Elas são os moldes de cada técnica.

## Fase 1 · BFS clássica e grid ([[02 - BFS classica]], [[03 - BFS em grid e grafos implicitos]])

| Ordem | Questão | Técnica | Listas | Enunciado |
|---|---|---|---|---|
| 1 ★ | [[1100 - Movimentos do Cavalo]] | BFS em grid | A, B, C | [beecrowd](https://judge.beecrowd.com/pt/problems/view/1100) |
| 2 | [[1905 - Policia e Ladrao]] | Alcançabilidade em grid | C | [beecrowd](https://judge.beecrowd.com/pt/problems/view/1905) |
| 3 | [[1952 - O Cavalo no Xadrez 3D]] | BFS em 3D | B, C | [beecrowd](https://judge.beecrowd.com/pt/problems/view/1952) |
| 4 | [[1799 - O Rato no Labirinto]] | Duas BFS somadas | B | [beecrowd](https://judge.beecrowd.com/pt/problems/view/1799) |
| 5 | [[1855 - Mapa do Meistre]] | Grid com detecção de ciclo | C | [beecrowd](https://judge.beecrowd.com/pt/problems/view/1855) |

## Fase 2 · Componentes e diâmetro ([[07 - Componentes, flood fill e diametro]])

| Ordem | Questão | Técnica | Listas | Enunciado |
|---|---|---|---|---|
| 6 | [[3061 - Manchas de Pele]] | Flood fill | C | [beecrowd](https://judge.beecrowd.com/pt/problems/view/3061) |
| 7 ★ | [[1907 - Coloracao de Cenarios de Jogos]] | Flood fill / componentes | C | [beecrowd](https://judge.beecrowd.com/pt/problems/view/1907) |
| 8 ★ | [[1621 - Labirinto]] | BFS dupla (diâmetro) | A, B, C | [beecrowd](https://judge.beecrowd.com/pt/problems/view/1621) |

## Fase 3 · Multi-fonte ([[04 - BFS multi-fonte]])

| Ordem | Questão | Técnica | Listas | Enunciado |
|---|---|---|---|---|
| 9 ★ | [[1583 - Contaminacao]] | BFS multi-fonte | C | [beecrowd](https://judge.beecrowd.com/pt/problems/view/1583) |
| 10 | [[1883 - Fuga de Ayutthaya]] | BFS multi-fonte + fuga | B | [beecrowd](https://judge.beecrowd.com/pt/problems/view/1883) |

## Fase 4 · Espaço de estados ([[05 - BFS em espaco de estados]])

| Ordem | Questão | Técnica | Listas | Enunciado |
|---|---|---|---|---|
| 11 ★ | [[1550 - Inversao]] | BFS em espaço de estados | B, C | [beecrowd](https://judge.beecrowd.com/pt/problems/view/1550) |
| 12 | [[1897 - Jogo Esperto]] | BFS em grafo implícito | C | [beecrowd](https://judge.beecrowd.com/pt/problems/view/1897) |
| 13 | [[1910 - Ajude Clotilde]] | BFS em estados com proibidos | C | [beecrowd](https://judge.beecrowd.com/pt/problems/view/1910) |
| 14 ★ | [[2032 - Jogo dos Oito]] | BFS em estados (8-puzzle) | B, C | [beecrowd](https://judge.beecrowd.com/pt/problems/view/2032) |

## Fase 5 · Pesos 0/1 ([[06 - BFS 0-1]])

| Ordem | Questão | Técnica | Listas | Enunciado |
|---|---|---|---|---|
| 15 ★ | [[LC 2290 - Minimum Obstacle Removal to Reach Corner]] | BFS 0-1 | extra | [LeetCode](https://leetcode.com/problems/minimum-obstacle-removal-to-reach-corner/) |

## Fase 6 · Pesos arbitrários ([[08 - Alem da BFS - Dijkstra e Floyd]])

| Ordem | Questão | Técnica | Listas | Enunciado |
|---|---|---|---|---|
| 16 ★ | [[1148 - Paises em Guerra]] | Dijkstra com restrição / Floyd | A | [beecrowd](https://judge.beecrowd.com/pt/problems/view/1148) |
| 17 | [[1123 - Desvio de Rota]] | Dijkstra modificado / Floyd | A | [beecrowd](https://judge.beecrowd.com/pt/problems/view/1123) |
| 18 | [[1655 - 106 Milhas Para Chicago]] | Dijkstra/Floyd multiplicativo | A | [beecrowd](https://judge.beecrowd.com/pt/problems/view/1655) |

## As listas originais

- **Lista A**, Questões de menor caminho Beecrowd (20/09): 1100, 1123, 1148, 1621, 1655
- **Lista B**, Beecrowd shortest path BFS (17/10): 1100, 1550, 1621, 1799, 1883, 1952, 2032
- **Lista C**, Questões de representação implícita e BFS (27/10): 1100, 1550, 1583, 1621, 1855, 1897, 1905, 1907, 1910, 1952, 2032, 3061
- **Extra**: LeetCode 2290

## Rodando o código

Os arquivos seguem o padrão do repositório [bmssp-proic](https://github.com/samuka7abr/bmssp-proic):

```
code/
  algorithms/          bfs.cpp, dfs.cpp, dijkstra.cpp, floyd-warshall.cpp
  beecrowd/
    Makefile
    <id>/sol.cpp
    <id>/IO/i.txt      exemplo de entrada
    <id>/IO/o.txt      saída esperada
    <id>/notes/
  leetcode/
    Makefile
    2290/...
```

```bash
cd "code/beecrowd"
make run X=1100     # compila e roda com IO/i.txt
make test X=1100    # compara com IO/o.txt e imprime OK
make clean
```
