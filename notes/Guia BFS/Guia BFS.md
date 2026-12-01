# Guia de estudos: grafos e BFS

Este guia é a apostila de grafos do [[PROIC]], com foco em busca em largura (BFS) e nas variações que aparecem em programação competitiva. Ele foi escrito para ser estudado em ordem, com uma base de 18 questões resolvidas e comentadas.

## Como usar

Cada módulo tem três partes: a **teoria** (amarrada ao Lucchesi, ao Diestel e ao Cormen), o **código de referência** no estilo do repositório e as **questões** que exercitam aquela ideia. Leia o módulo, resolva as questões dele seguindo o método da [[Trilha de questoes]], e só depois avance.

Não pule o módulo 02. Todas as variações depois dele são o mesmo teorema com uma peça trocada:

| Variação | O que muda em relação à BFS clássica |
|---|---|
| Grid / implícito | os vizinhos são gerados, não armazenados |
| Multi-fonte | S₀ é um conjunto, não um vértice |
| Espaço de estados | o vértice é uma situação, não um lugar |
| 0-1 | aresta de peso 0 coloca o vizinho na frente da fila |
| Dijkstra | a fila vira uma fila de prioridade |

## Módulos

1. [[01 - Grafos e representacao]]: vocabulário dos livros, lista vs matriz, grafo implícito
2. [[02 - BFS classica]]: Teorema 3 do Lucchesi, lemas do Cormen, árvore de BFS, bipartição
3. [[03 - BFS em grid e grafos implicitos]]: vetores de direção, cavalo 2D e 3D, grafo funcional
4. [[04 - BFS multi-fonte]]: supervértice, corrida contra o fogo
5. [[05 - BFS em espaco de estados]]: distância par/ímpar do Lucchesi, 8-puzzle, estados proibidos
6. [[06 - BFS 0-1]]: deque, invariante de dois níveis, ponte para o Dijkstra
7. [[07 - Componentes, flood fill e diametro]]: componentes, flood fill, diâmetro de árvore
8. [[08 - Alem da BFS - Dijkstra e Floyd]]: pesos arbitrários, caminho multiplicativo, ligação com o BMSSP

## Questões

A ordem recomendada e o método de estudo estão na [[Trilha de questoes]]. As notas de cada questão ficam em `Questoes/` e o código em `code/`.

## Bibliografia

- **Lucchesi**, C. L. *Introdução à Teoria dos Grafos*. 12º Colóquio Brasileiro de Matemática, IMPA, 1979. [[Introducao_a_teoria_dos_grafos_Lucchesi.pdf]]. Usado principalmente o cap. II (Conexidade e Separação), Teorema 3 e exercícios 9 a 20.
- **Diestel**, R. *Graph Theory*. Springer, Graduate Texts in Mathematics. [[graph-theory-diesel.pdf]] (o PDF da pasta contém o cap. 1, The Basics). Usadas as seções 1.1, 1.3 a 1.7 e 1.10.
- **Cormen**, T. H.; Leiserson, C. E.; Rivest, R. L.; Stein, C. *Introduction to Algorithms* (em português, *Algoritmos: Teoria e Prática*). Cap. 22, 24 e 25 da 3ª edição (cap. 20, 22 e 23 da 4ª). Não está na pasta Material.
- Vídeos, slides e listas complementares em [[Fontes e materiais]].

## Notas de leitura relacionadas

- [[Lucchesi cap I - Grafos]]
- [[Lucchesi cap II - Conexidade e Separacao]]
- [[Lucchesi cap III - Grau]]
