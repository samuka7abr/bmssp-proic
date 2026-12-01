# Fontes e materiais

Material complementar à bibliografia do [[Guia BFS]] (Lucchesi, Diestel, Cormen). Cada link foi aberto e cada vídeo foi conferido pelo título e pelo canal na data de criação desta nota (17/11/2026). Use os vídeos para a intuição e o texto (livros e notas) para a prova.

## Como usar

- **Antes de cada módulo:** um vídeo curto do tópico, para ter a imagem na cabeça.
- **Durante:** os livros e as notas de aula, para as definições e provas.
- **Depois:** as listas extras (CSES, USACO Guide) para fixar com problemas que você ainda não viu.

## Livros e notas de aula (texto)

| Material                                                                                                                                                                | Autor / instituição                                                  | Idioma | Para que serve                                                                                                                                                                                                                                                                                                                                                                 |
| ----------------------------------------------------------------------------------------------------------------------------------------------------------------------- | -------------------------------------------------------------------- | ------ | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ |
| [Algoritmos para Grafos: busca em largura](https://users.ime.usp.br/~pf/algoritmos_para_grafos/aulas/bfs.html)                                                          | Paulo Feofiloff, IME-USP                                             | PT     | BFS em C, vetor de pais, árvore de BFS, custo com lista e matriz. O site inteiro ([índice](https://users.ime.usp.br/~pf/algoritmos_para_grafos/)) é a melhor referência em português; veja também [bipartição](https://users.ime.usp.br/~pf/algoritmos_para_grafos/aulas/bipartite.html) e [Dijkstra](https://users.ime.usp.br/~pf/algoritmos_para_grafos/aulas/dijkstra.html) |
| [Grafos, Tópicos Especiais em Algoritmos](https://danielsaad.com/TEA-BCC-IFB/notas-de-aula/grafos/)                                                                     | IFB Taguatinga, curso de Ciência da Computação (site danielsaad.com) | PT     | Notas de aula voltadas a maratona, feitas aqui em Brasília. Cobrem DFS, BFS, componentes, flood fill, bipartição, CFC, Dijkstra, Bellman-Ford e Floyd, com código em C++                                                                                                                                                                                                       |
| [Caminhos e busca em largura](https://sites.google.com/site/maratonaufabc/topicos/grafos/buscalargura)                                                                  | Maratona UFABC                                                       | PT     | Pseudocódigo e animação da BFS                                                                                                                                                                                                                                                                                                                                                 |
| [Competitive Programmer's Handbook](https://cses.fi/book/book.pdf)                                                                                                      | Antti Laaksonen (CSES)                                               | EN     | Livro gratuito. Os cap. 11 a 13 cobrem representação, travessias e caminho mínimo de forma bem direta                                                                                                                                                                                                                                                                          |
| [cp-algorithms: Breadth-first search](https://cp-algorithms.com/graph/breadth-first-search.html)                                                                        | cp-algorithms                                                        | EN     | BFS com aplicações: componentes, caminho, ciclo mínimo, arestas em algum caminho mínimo                                                                                                                                                                                                                                                                                        |
| [cp-algorithms: 0-1 BFS](https://cp-algorithms.com/graph/01_bfs.html)                                                                                                   | cp-algorithms                                                        | EN     | O texto de referência para o [[06 - BFS 0-1]], incluindo a generalização de Dial                                                                                                                                                                                                                                                                                               |
| [cp-algorithms: Dijkstra](https://cp-algorithms.com/graph/dijkstra.html) e [Floyd-Warshall](https://cp-algorithms.com/graph/all-pair-shortest-path-floyd-warshall.html) | cp-algorithms                                                        | EN     | Para o [[08 - Alem da BFS - Dijkstra e Floyd]]                                                                                                                                                                                                                                                                                                                                 |

## Vídeos: português

| Vídeo | Canal | Para que serve |
|---|---|---|
| [Aula 6 - BFS](https://www.youtube.com/watch?v=_CQ0kQmZhG4) | Maratona UFMG | Aula de maratona: BFS, distâncias, grid. Combina com o [[02 - BFS classica]] e o [[03 - BFS em grid e grafos implicitos]] |
| [Aula 5 - Introdução aos Grafos e DFS](https://www.youtube.com/watch?v=2AS8SbpmC7o) | Maratona UFMG | A aula anterior da mesma série, para o [[01 - Grafos e representacao]] |
| [Aula 7 - Dijkstra](https://www.youtube.com/watch?v=Kue4UUxstoU) | Maratona UFMG | Continuação natural para o módulo 08 |
| [BFS - Algoritmo de Busca em Largura](https://www.youtube.com/watch?v=b7guo8KcJ_w) | Aulas de Computação | Explicação didática da BFS, passo a passo |
| [Algoritmo de Dijkstra](https://www.youtube.com/watch?v=ftYNBrMVOYQ) | Aulas de Computação | Mesma série, Dijkstra |
| [Estrutura de Dados, Aula 27: Grafos, busca em largura](https://www.youtube.com/watch?v=RNJxSV3BmcI) | UNIVESP | Aula universitária mais formal |
| [Estrutura de Dados, Aula 28: Algoritmo de Dijkstra](https://www.youtube.com/watch?v=ovkITlgyJ2s) | UNIVESP | Continuação |
| [Introdução a Programação Competitiva, Aula 5: Grafos, DFS e BFS](https://www.youtube.com/watch?v=z3hsECuv3mM) | SamuellH12 | Visão de programação competitiva, com implementação |
| [Busca em Grafos, OBI](https://www.youtube.com/watch?v=Ucd0EdNZBIE) | GEMA, Maratonas de Programação | Buscas com foco em problemas de olimpíada |

## Vídeos: inglês

| Vídeo                                                                                             | Canal                                          | Para que serve                                                                                                                                                                                   |
| ------------------------------------------------------------------------------------------------- | ---------------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ |
| [Lecture 13: Breadth-First Search (BFS)](https://www.youtube.com/watch?v=s-CYnVz-uh4)             | MIT OpenCourseWare (6.006, 2011, Erik Demaine) | A aula clássica. Termina usando BFS no grafo de estados do cubo mágico, que é o [[05 - BFS em espaco de estados]]                                                                                |
| [9. Breadth-First Search](https://www.youtube.com/watch?v=oFVYVzlvk9c)                            | MIT OpenCourseWare (6.006, 2020)               | Versão mais nova, com árvore de caminhos mínimos. [Página da aula com notas](https://ocw.mit.edu/courses/6-006-introduction-to-algorithms-spring-2020/resources/lecture-9-breadth-first-search/) |
| [Breadth First Search Algorithm, Shortest Path](https://www.youtube.com/watch?v=oDqjPvD54Ss)      | WilliamFiset                                   | BFS e reconstrução do caminho, com animação                                                                                                                                                      |
| [Breadth First Search grid shortest path](https://www.youtube.com/watch?v=KiCBXu4P-2Y)            | WilliamFiset                                   | BFS em grid como grafo implícito. Perfeito para o módulo 03                                                                                                                                      |
| [Algorithms Course: Graph Theory Tutorial](https://www.youtube.com/watch?v=09_LlHjoEiY)           | freeCodeCamp.org (William Fiset)               | Curso longo; inclui os dois vídeos acima e Dijkstra, Floyd, componentes                                                                                                                          |
| [Multi Source BFS: Tutorial with Code](https://www.youtube.com/watch?v=xvi8PqRrAyU)               | Luv (CP Course, ep. 81)                        | Para o [[04 - BFS multi-fonte]]                                                                                                                                                                  |
| [0-1 BFS: What is it, How to Code](https://www.youtube.com/watch?v=SQOQ99stCas)                   | Luv (CP Course, ep. 80)                        | Para o [[06 - BFS 0-1]]                                                                                                                                                                          |
| [Monsters, CSES Graphs, Multi-Source BFS](https://www.youtube.com/watch?v=0j-gnjrBh-I)            | Harsh                                          | Resolução do CSES Monsters, que é o [[1883 - Fuga de Ayutthaya]] com outra roupa                                                                                                                 |
| [This is how Paint's bucket fill works (Flood fill)](https://www.youtube.com/watch?v=VuiXOc81UDM) | Inside code                                    | Flood fill, para o [[07 - Componentes, flood fill e diametro]]                                                                                                                                   |

## Visualizadores

- [VisuAlgo: Graph Traversal (DFS/BFS)](https://visualgo.net/en/dfsbfs). Desenhe o seu grafo e veja a fila evoluir. Tem bipartição, componentes e ordenação topológica. Faça os rastreios das notas aqui e compare.

## Listas extras para depois da trilha

| Lista | O que tem |
|---|---|
| [USACO Guide: Graph Traversal](https://usaco.guide/silver/graph-traversal) | BFS e DFS, com problemas classificados por dificuldade |
| [USACO Guide: Flood Fill](https://usaco.guide/silver/flood-fill) | Componentes em grid, com o aviso sobre recursão e pilha |
| [USACO Guide: Unweighted Shortest Paths](https://usaco.guide/gold/unweighted-shortest-paths) | BFS como caminho mínimo, com 0-1 BFS como extensão |
| [CSES Problem Set](https://cses.fi/problemset/), seção Graph Algorithms | Em ordem: [Counting Rooms](https://cses.fi/problemset/task/1192) (flood fill), [Labyrinth](https://cses.fi/problemset/task/1193) (BFS com caminho), [Message Route](https://cses.fi/problemset/task/1667) (BFS em lista), [Building Teams](https://cses.fi/problemset/task/1668) (bipartição), [Monsters](https://cses.fi/problemset/task/1194) (multi-fonte), [Shortest Routes I](https://cses.fi/problemset/task/1671) (Dijkstra) |

## Para a pesquisa (BMSSP)

- Duan, Mao, Mao, Shu e Yin, [Breaking the Sorting Barrier for Directed Single-Source Shortest Paths](https://arxiv.org/abs/2504.17033), arXiv:2504.17033 (2025). Algoritmo determinístico O(m log^(2/3) n) para SSSP com pesos reais não negativos, abaixo do custo do Dijkstra com heap em grafos esparsos. A sub-rotina BMSSP é o tema do repositório [bmssp-proic](https://github.com/samuka7abr/bmssp-proic). Leia depois de terminar o [[08 - Alem da BFS - Dijkstra e Floyd]].
