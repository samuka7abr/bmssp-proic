# Guia de estudos: grafos e DFS

Este guia continua o [[Guia BFS]] e cobre a busca em profundidade (DFS) com as variações que aparecem em programação competitiva. Por enquanto ele só separa os conteúdos em módulos. A teoria e o código de referência de cada módulo ainda precisam ser escritos. As questões de cada módulo estão na [[Trilha de questoes DFS]].

## Como usar

Siga os módulos em ordem. Para cada um, estude os tópicos listados e resolva as questões da fase correspondente na [[Trilha de questoes DFS]], com o mesmo método de 7 passos da [[Trilha de questoes]] do guia de BFS.

Não pule o módulo 01. Os módulos seguintes reaproveitam a mesma DFS e só mudam o que ela guarda ou o que ela faz ao voltar da recursão.

## BFS × DFS

| | BFS | DFS |
|---|---|---|
| Estrutura | fila | pilha (recursão) |
| Ordem de visita | por camadas de distância | vai fundo e volta (backtrack) |
| Responde bem | menor número de arestas | estrutura do grafo: ciclos, ordem, pontes, componentes fortes |
| Informação extra | dist[v] | tin[v], tout[v], pai na árvore de DFS, low[v] |
| Custo | O(V + E) | O(V + E) |

As duas resolvem alcançabilidade, componentes e bipartição. A DFS é a única das duas que resolve ordenação topológica por pós-ordem, pontes, articulações, SCC e Euler.

## O que muda em relação à DFS clássica

| Variação | O que muda |
|---|---|
| Componentes / flood fill | a DFS é reiniciada em cada vértice ainda não visitado |
| Ciclo em dirigido | visitado passa a ter três cores, e uma aresta para um vértice cinza é ciclo |
| Ordenação topológica | a resposta é a ordem de saída (pós-ordem) invertida |
| Bipartição | cada vértice recebe a cor oposta à do pai |
| DFS em árvore | basta lembrar o pai; a resposta de v combina as respostas dos filhos na volta |
| Pontes e articulações | além de tin, guarda low (menor tin alcançável por uma aresta de retorno) |
| SCC | duas passadas (G e Gᵀ) ou uma passada com pilha e low |
| Backtracking | desmarca o vértice ao voltar; o grafo é a árvore de decisões |
| Euler | marca arestas usadas em vez de vértices e registra o caminho na pós-ordem |
| Euler tour | tin e tout transformam uma subárvore num intervalo contíguo |

## Módulos

### 01 · DFS clássica

- Versão recursiva e versão com pilha explícita (limite de recursão em grids grandes)
- Árvore de DFS e vetor de pais
- Tempos de entrada e saída (tin, tout) e a estrutura de parênteses
- Classificação de arestas: árvore, retorno, avanço e cruzamento
- Teorema do caminho branco
- Complexidade O(V + E) com lista de adjacência e O(V²) com matriz

### 02 · Componentes, alcançabilidade e flood fill

- Contar e rotular componentes conexas
- Flood fill em grid e tamanho de cada região
- "Quem alcança v": DFS no grafo invertido
- Ligação com o [[07 - Componentes, flood fill e diametro]] do guia de BFS, que faz o mesmo com fila

### 03 · Detecção de ciclo

- Não dirigido: aresta para um visitado que não é o pai (cuidado com arestas paralelas)
- Dirigido: cores branco/cinza/preto e aresta de retorno
- Recuperar o ciclo pelo vetor de pais
- Grafo funcional (cada vértice com exatamente uma aresta de saída): contar ciclos

### 04 · Ordenação topológica e DAG

- Pós-ordem invertida como ordem topológica
- Ciclo implica que não existe ordem topológica
- DP em DAG com DFS e memo: maior caminho e contagem de caminhos
- Kahn (com fila ou min-heap) como alternativa, obrigatória quando o problema pede a menor ordem lexicográfica

### 05 · Bipartição

- 2-coloração por DFS e grafos desconexos
- Bipartido se e somente se não tem ciclo ímpar
- Bipartição do grafo complementar
- Ligação com a bipartição do [[02 - BFS classica]]

### 06 · DFS em árvore

- Profundidade e distância à raiz com pesos
- Tamanho de subárvore e somas de subárvore em pós-ordem
- Diâmetro: duas DFS ou as duas maiores alturas de cada vértice; raio a partir do diâmetro
- DP em árvore com estados (ex.: vértice usado ou livre)
- Rerooting: segunda DFS que passa a resposta do pai para o filho
- LCA ingênuo por profundidade

### 07 · Pontes e pontos de articulação

- tin e low (low-link de Tarjan)
- Ponte: low[v] > tin[u]; articulação: low[v] ≥ tin[u], com a raiz como caso especial (dois ou mais filhos)
- Arestas paralelas: ignorar a aresta pelo id, não pelo vértice pai
- Componentes 2-aresta-conexas e árvore de pontes

### 08 · Componentes fortemente conexas e 2-SAT

- Teste de conexidade forte com duas DFS (G e Gᵀ)
- Kosaraju e Tarjan
- Grafo condensado é um DAG, então reaproveita o módulo 04
- 2-SAT: grafo de implicações, insatisfazível quando x e ¬x estão na mesma SCC

### 09 · Backtracking e DFS em espaço de estados

- Árvore de decisões: incluir/excluir, permutações
- Marcar ao entrar e desmarcar ao voltar
- Poda e DFS com memo em (vértice, máscara)
- Contraste com o [[05 - BFS em espaco de estados]]: a BFS acha o menor número de passos, a DFS enumera soluções ou decide se existe alguma

### 10 · Euler

- Condições de existência por grau (não dirigido e dirigido) e conexidade
- Algoritmo de Hierholzer
- Sequência de De Bruijn como circuito euleriano
- Carteiro chinês: Euler + emparelhar os vértices de grau ímpar
- Euler tour em árvore: tin/tout, consultas de subárvore com BIT e teste de ancestral

## Questões

A ordem recomendada e o mapeamento questão → sub-tópico estão na [[Trilha de questoes DFS]].
