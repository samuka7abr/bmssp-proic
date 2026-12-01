# Trilha de questões DFS

As questões estão organizadas por **técnica**, uma fase por módulo do [[Guia DFS]]. Em cada fase, a tabela principal é do beecrowd e a tabela de extras é do LeetCode e do CSES, que cobrem melhor pontes, SCC, 2-SAT, DP em árvore e Euler.

O método de estudo é o mesmo da [[Trilha de questoes]] do guia de BFS. As questões marcadas com ★ são os moldes de cada técnica.

Sobre os dados:
- Número e nome de cada questão foram conferidos. O beecrowd bloqueia acesso automático, então os números do beecrowd foram conferidos em listas e datasets de enunciados.
- A coluna "Modelagem" resume vértice, aresta e o que a DFS calcula, para saber de que trata cada questão. Ela não substitui a leitura do enunciado.
- A dificuldade do LeetCode é a oficial. As do beecrowd e do CSES são estimativas.

Algumas questões do guia de BFS também servem para treinar DFS: 3061 e 1907 (flood fill) e 1855 (ciclo em grid).

## Fase 1 · DFS clássica e componentes (módulos 01 e 02)

| Ordem | Questão | Sub-tópico | Modelagem | Dif. | Enunciado |
|---|---|---|---|---|---|
| 1 ★ | 1082 · Componentes Conexos | listar componentes | vértice = letra, aresta = ligação; uma DFS por vértice não visitado lista cada componente | fácil | [beecrowd](https://judge.beecrowd.com/pt/problems/view/1082) |
| 2 | 1835 · Promessa de Campanha | contar componentes | vértice = cidade, aresta = estrada; resposta = componentes − 1 | fácil | [beecrowd](https://judge.beecrowd.com/pt/problems/view/1835) |
| 3 | 1076 · Desenhando Labirintos | alcançabilidade | vértice = ponto, aresta = traço (sem ciclos); resposta = 2 × arestas alcançáveis da origem | fácil | [beecrowd](https://judge.beecrowd.com/pt/problems/view/1076) |
| 4 | 2246 · Ladrilhos | flood fill em grid | vértice = célula, aresta = vizinho de mesma cor; tamanho de cada região, fica a menor | fácil | [beecrowd](https://judge.beecrowd.com/pt/problems/view/2246) |
| 5 ★ | 1081 · DFSr - Hierarquia de Profundidade | árvore de DFS | grafo dirigido; imprime a hierarquia da DFS com indentação pela profundidade | média | [beecrowd](https://judge.beecrowd.com/pt/problems/view/1081) |
| 6 | 1706 · Pontes Mágicas | componente + paridade | vértice = torre, aresta = ponte; em cada componente o número de torres "B" tem de ser par | média | [beecrowd](https://judge.beecrowd.com/pt/problems/view/1706) |

Extras:

| Questão | Sub-tópico | Modelagem | Dif. | Enunciado |
|---|---|---|---|---|
| LC 200 · Number of Islands | flood fill em grid | vértice = célula '1', aresta = vizinho 4-dir; conta quantas DFS são iniciadas | média | [LeetCode](https://leetcode.com/problems/number-of-islands/) |
| LC 547 · Number of Provinces | componentes com matriz | vértice = cidade, aresta = isConnected[i][j] = 1; conta componentes | média | [LeetCode](https://leetcode.com/problems/number-of-provinces/) |
| CSES 1666 · Building Roads | componentes + reconstrução | um representante por componente, liga representantes consecutivos (k − 1 estradas) | fácil | [CSES](https://cses.fi/problemset/task/1666) |
| LC 417 · Pacific Atlantic Water Flow | alcançabilidade reversa multi-fonte | sobe a partir de cada borda; resposta = interseção dos dois conjuntos alcançados | média | [LeetCode](https://leetcode.com/problems/pacific-atlantic-water-flow/) |

Outras opções no beecrowd: 2440 Famílias de Troia, 2412 Tarzan, 1445 Quem Vai à Festa?, 1862 Casas de Westeros, 1469 Chefe (DFS no grafo invertido), 3356 Reprodução Controlada (ancestrais).

## Fase 2 · Detecção de ciclo (módulo 03)

| Ordem | Questão | Sub-tópico | Modelagem | Dif. | Enunciado |
|---|---|---|---|---|---|
| 7 ★ | 2357 · Violência em Sildávia | ciclo em não dirigido | vértice = cidade, aresta = estrada; aresta para visitado que não é o pai = ciclo | fácil | [beecrowd](https://judge.beecrowd.com/pt/problems/view/2357) |
| 8 ★ | 1610 · Dudu Faz Serviço | ciclo em dirigido (3 cores) | vértice = documento, arco = dependência; encontrar vértice cinza = ciclo | média | [beecrowd](https://judge.beecrowd.com/pt/problems/view/1610) |
| 9 | 1902 · Sociedade Brasileira Casamenteira | ciclos em grafo funcional | cada pessoa aponta para uma só; conta os ciclos distintos | média | [beecrowd](https://judge.beecrowd.com/pt/problems/view/1902) |
| 10 | 1948 · Compilador | ciclo de dependências | vértice = variável, arco = usa outra variável; ciclo ou variável indefinida = erro | média | [beecrowd](https://judge.beecrowd.com/pt/problems/view/1948) |
| 11 | 1951 · Validador de Circuitos | DAG + alcançabilidade | checa ausência de ciclo, DFS das entradas e DFS no grafo invertido das saídas | difícil | [beecrowd](https://judge.beecrowd.com/pt/problems/view/1951) |

Extras:

| Questão | Sub-tópico | Modelagem | Dif. | Enunciado |
|---|---|---|---|---|
| LC 207 · Course Schedule | ciclo em dirigido | vértice = curso, aresta = pré-requisito; aresta para cinza = impossível | média | [LeetCode](https://leetcode.com/problems/course-schedule/) |
| LC 802 · Find Eventual Safe States | ciclo em dirigido, classificação por cor | seguro = termina preto sem alcançar vértice cinza | média | [LeetCode](https://leetcode.com/problems/find-eventual-safe-states/) |
| CSES 1669 · Round Trip | ciclo em não dirigido + recuperação | aresta para visitado ≠ pai, reconstrói o ciclo pelos pais | média | [CSES](https://cses.fi/problemset/task/1669) |
| CSES 1678 · Round Trip II | ciclo em dirigido + recuperação | aresta para vértice cinza, imprime o ciclo pela pilha | média | [CSES](https://cses.fi/problemset/task/1678) |

## Fase 3 · Ordenação topológica e DAG (módulo 04)

| Ordem | Questão | Sub-tópico | Modelagem | Dif. | Enunciado |
|---|---|---|---|---|---|
| 12 ★ | 2545 · Manyfile | maior caminho em DAG | vértice = arquivo, arco = dependência; rodadas = nível máximo (DFS com memo), −1 se houver ciclo | média | [beecrowd](https://judge.beecrowd.com/pt/problems/view/2545) |
| 13 | 2403 · Escalonamento Ótimo | topológica lexicográfica + ciclo | vértice = tarefa, arco = precedência; "*" se houver ciclo. A menor ordem lexicográfica exige Kahn com min-heap | média | [beecrowd](https://judge.beecrowd.com/pt/problems/view/2403) |
| 14 | 1792 · Ataque Programado | topológica com escolha gulosa | vértice = posto, arco = linha de visão; entre os disponíveis, escolhe o de menos inimigos | difícil | [beecrowd](https://judge.beecrowd.com/pt/problems/view/1792) |
| 15 | 1669 · Todos os Discos Considerados | topológica com 2 filas | vértice = pacote, arco = dependência; alterna DVD 1 e DVD 2 minimizando as trocas | difícil | [beecrowd](https://judge.beecrowd.com/pt/problems/view/1669) |

Extras:

| Questão | Sub-tópico | Modelagem | Dif. | Enunciado |
|---|---|---|---|---|
| LC 210 · Course Schedule II ★ | topológica por pós-ordem | pós-ordem invertida; vazio se houver ciclo | média | [LeetCode](https://leetcode.com/problems/course-schedule-ii/) |
| CSES 1680 · Longest Flight Route | maior caminho em DAG + reconstrução | dp[v] = maior caminho v → n, guarda o sucessor | média | [CSES](https://cses.fi/problemset/task/1680) |
| CSES 1681 · Game Routes | contagem de caminhos em DAG | ways[v] = Σ ways[filho] mod 1e9+7 | média | [CSES](https://cses.fi/problemset/task/1681) |
| LC 329 · Longest Increasing Path in a Matrix | DP em DAG implícito | vértice = célula, aresta = vizinho maior; memo[v] = 1 + max memo[vizinho] | difícil | [LeetCode](https://leetcode.com/problems/longest-increasing-path-in-a-matrix/) |

## Fase 4 · Bipartição (módulo 05)

| Ordem | Questão | Sub-tópico | Modelagem | Dif. | Enunciado |
|---|---|---|---|---|---|
| 16 ★ | 2131 · Mesa da Sra. Montagny! | teste de bipartição | vértice = pessoa, aresta = inimizade; tenta 2-colorir | fácil | [beecrowd](https://judge.beecrowd.com/pt/problems/view/2131) |
| 17 | 1979 · Salas Separadas | bipartição | vértice = aluno, aresta = amizade; 2 salas existem se o grafo é bipartido | média | [beecrowd](https://judge.beecrowd.com/pt/problems/view/1979) |
| 18 | 1955 · See World | bipartição do complemento | aresta onde a matriz tem 0; bipartido = "Bazinga!" | média | [beecrowd](https://judge.beecrowd.com/pt/problems/view/1955) |
| 19 | 1415 · Galou Está de Volta! | 2-coloração com propagação | vértice = engrenagem (grade hexagonal); propaga o sentido de giro, conflito = bloqueada | difícil | [beecrowd](https://judge.beecrowd.com/pt/problems/view/1415) |

Extras:

| Questão | Sub-tópico | Modelagem | Dif. | Enunciado |
|---|---|---|---|---|
| CSES 1668 · Building Teams | 2-coloração com saída | vértice = aluno, aresta = amizade; imprime a cor ou IMPOSSIBLE | fácil | [CSES](https://cses.fi/problemset/task/1668) |
| LC 785 · Is Graph Bipartite? | bipartição em desconexo | colore alternado, conflito = não bipartido | média | [LeetCode](https://leetcode.com/problems/is-graph-bipartite/) |
| LC 886 · Possible Bipartition | 2-coloração por restrições | vértice = pessoa, aresta = "não gosta" | média | [LeetCode](https://leetcode.com/problems/possible-bipartition/) |

## Fase 5 · DFS em árvore (módulo 06)

| Ordem | Questão | Sub-tópico | Modelagem | Dif. | Enunciado |
|---|---|---|---|---|---|
| 20 ★ | 2666 · Imposto Real | soma de subárvore | pós-ordem soma o ouro da subárvore; custo += ⌈ouro/C⌉ × peso × 2 | média | [beecrowd](https://judge.beecrowd.com/pt/problems/view/2666) |
| 21 ★ | 1994 · Imperialismo | diâmetro → raio | árvore dada pelo pai; duas DFS acham o diâmetro D, resposta ⌈D/2⌉ | média | [beecrowd](https://judge.beecrowd.com/pt/problems/view/1994) |
| 22 | 2079 · Produto de Guerra | guloso/DP em pós-ordem | um vértice entra na resposta se nenhum filho entrou | média | [beecrowd](https://judge.beecrowd.com/pt/problems/view/2079) |
| 23 | 1751 · Alpinista Intrépido | subárvore de Steiner | soma das arestas até os amigos menos o maior caminho raiz → amigo | média | [beecrowd](https://judge.beecrowd.com/pt/problems/view/1751) |
| 24 | 1692 · Curo Ataque | diâmetro | servidores em árvore; diâmetro com ajuste por K | difícil | [beecrowd](https://judge.beecrowd.com/pt/problems/view/1692) |
| 25 | 1135 · Colônia de Formigas | profundidade + LCA | dist(u) + dist(v) − 2·dist(lca) | difícil | [beecrowd](https://judge.beecrowd.com/pt/problems/view/1135) |

Extras:

| Questão | Sub-tópico | Modelagem | Dif. | Enunciado |
|---|---|---|---|---|
| CSES 1674 · Subordinates | tamanho de subárvore | sz[v] − 1 em pós-ordem | fácil | [CSES](https://cses.fi/problemset/task/1674) |
| LC 543 · Diameter of Binary Tree | diâmetro por alturas | retorna a altura e atualiza max(hL + hR) | fácil | [LeetCode](https://leetcode.com/problems/diameter-of-binary-tree/) |
| CSES 1132 · Tree Distances I | distância máxima por vértice | max(dist até as duas pontas do diâmetro) | média | [CSES](https://cses.fi/problemset/task/1132) |
| CSES 1130 · Tree Matching | DP em árvore | dp[v][livre/emparelhado] = maior emparelhamento | média | [CSES](https://cses.fi/problemset/task/1130) |
| LC 834 · Sum of Distances in Tree ★ | rerooting | 2ª DFS: ans[filho] = ans[pai] − sz[filho] + (n − sz[filho]) | difícil | [LeetCode](https://leetcode.com/problems/sum-of-distances-in-tree/) |

Outras opções: 1499 Junte Dois Reinos (beecrowd, diâmetro + excentricidade, difícil) e CSES 1133 Tree Distances II (rerooting, equivalente ao LC 834).

## Fase 6 · Pontes e pontos de articulação (módulo 07)

| Ordem | Questão | Sub-tópico | Modelagem | Dif. | Enunciado |
|---|---|---|---|---|---|
| 26 ★ | 1790 · Detectando Pontes | contar pontes | conta as arestas com low[v] > tin[u] | média | [beecrowd](https://judge.beecrowd.com/pt/problems/view/1790) |
| 27 ★ | 3044 · Manutenção | pontos de articulação | lista os computadores cuja remoção desconecta a rede | média | [beecrowd](https://judge.beecrowd.com/pt/problems/view/3044) |
| 28 | 2894 · Vírus | ponte + tamanho de subárvore | com arestas paralelas; para cada ponte, o tamanho do lado isolado, fica o maior | difícil | [beecrowd](https://judge.beecrowd.com/pt/problems/view/2894) |
| 29 | 1314 · Labirintos de Cerca Viva | pontes + DSU | une só as pontas das pontes; caminho único entre S e T ⇔ mesmo conjunto | difícil | [beecrowd](https://judge.beecrowd.com/pt/problems/view/1314) |
| 30 | 1988 · Circuitos Turísticos | componentes 2-aresta-conexas | conta arestas a adicionar para eliminar as pontes (modelagem deduzida só do enunciado) | difícil | [beecrowd](https://judge.beecrowd.com/pt/problems/view/1988) |

Extras:

| Questão | Sub-tópico | Modelagem | Dif. | Enunciado |
|---|---|---|---|---|
| CSES 2076 · Necessary Roads | pontes | lista todas as pontes via tin/low | média | [CSES](https://cses.fi/problemset/task/2076) |
| CSES 2077 · Necessary Cities | pontos de articulação | low[v] ≥ tin[u], raiz com 2 ou mais filhos | média | [CSES](https://cses.fi/problemset/task/2077) |
| LC 1192 · Critical Connections in a Network | pontes | (u, v) é ponte se low[v] > tin[u] | difícil | [LeetCode](https://leetcode.com/problems/critical-connections-in-a-network/) |
| LC 1568 · Minimum Number of Days to Disconnect Island | articulação em grid | resposta 0 (já desconexo), 1 (existe articulação) ou 2 | difícil | [LeetCode](https://leetcode.com/problems/minimum-number-of-days-to-disconnect-island/) |

## Fase 7 · SCC e 2-SAT (módulo 08)

| Ordem | Questão | Sub-tópico | Modelagem | Dif. | Enunciado |
|---|---|---|---|---|---|
| 31 ★ | 1128 · Ir e Vir | teste de conexidade forte | mão dupla = 2 arcos; DFS do vértice 1 em G e em Gᵀ | fácil | [beecrowd](https://judge.beecrowd.com/pt/problems/view/1128) |
| 32 | 2429 · Rodovia | teste de conexidade forte | mesma ideia do 1128, com rodovias de mão única | fácil | [beecrowd](https://judge.beecrowd.com/pt/problems/view/2429) |
| 33 ★ | 1677 · A Base de um Grafo | SCCs sorvedouras | vértices das SCCs sem arco de saída no grafo condensado | média | [beecrowd](https://judge.beecrowd.com/pt/problems/view/1677) |
| 34 | 1903 · Cadeia Alimentar | condensação + semiconexidade | Kosaraju, depois testa se todo par tem caminho u → v ou v → u no DAG condensado | difícil | [beecrowd](https://judge.beecrowd.com/pt/problems/view/1903) |
| 35 | 1442 · Desvio de Rua | SCC + pontes | grafo misto; testa conexidade forte e procura pontes entre as ruas de mão dupla | difícil | [beecrowd](https://judge.beecrowd.com/pt/problems/view/1442) |
| 36 ★ | 1348 · X-Mart | 2-SAT | cliente gera (a ∨ b) e (¬c ∨ ¬d); Kosaraju no grafo de implicações | difícil | [beecrowd](https://judge.beecrowd.com/pt/problems/view/1348) |

Extras:

| Questão | Sub-tópico | Modelagem | Dif. | Enunciado |
|---|---|---|---|---|
| CSES 1682 · Flight Routes Check | conexidade forte | DFS de 1 em G e em Gᵀ; se falhar, imprime o par que falta | fácil | [CSES](https://cses.fi/problemset/task/1682) |
| CSES 1683 · Planets and Kingdoms | rotular SCCs | id da SCC de cada vértice | média | [CSES](https://cses.fi/problemset/task/1683) |
| CSES 1686 · Coin Collector | condensação + DP no DAG | SCC com peso = soma das moedas, maior caminho no condensado | difícil | [CSES](https://cses.fi/problemset/task/1686) |
| CSES 1684 · Giant Pizza | 2-SAT | aresta ¬a → b e ¬b → a; insatisfazível se x e ¬x na mesma SCC | difícil | [CSES](https://cses.fi/problemset/task/1684) |

O 1442 fica nesta fase, e não na 6, porque precisa das duas técnicas.

## Fase 8 · Backtracking (módulo 09)

| Ordem | Questão | Sub-tópico | Modelagem | Dif. | Enunciado |
|---|---|---|---|---|---|
| 37 ★ | 1401 · Gerando Permutações Ordenadas Rapidamente | permutações sem repetição | estado = prefixo + multiconjunto restante, em ordem lexicográfica | fácil | [beecrowd](https://judge.beecrowd.com/pt/problems/view/1401) |
| 38 | 2585 · Dominó Incompleto | maior cadeia | estado = (ponta atual, peças usadas); testa as duas orientações | média | [beecrowd](https://judge.beecrowd.com/pt/problems/view/2585) |
| 39 | 1484 · Tecle & Some | enumerar todas as soluções | estado = (soma parcial, dígitos usados) | difícil | [beecrowd](https://judge.beecrowd.com/pt/problems/view/1484) |
| 40 | 1482 · Noite no Museu | DFS em (vértice, máscara) | estado = (museu, conjunto visitado, tempo); memo/poda maximiza museus | difícil | [beecrowd](https://judge.beecrowd.com/pt/problems/view/1482) |
| 41 | 1275 · Light Up | quebra-cabeça com poda | tabuleiro parcial de lâmpadas com restrições das barreiras numeradas | difícil | [beecrowd](https://judge.beecrowd.com/pt/problems/view/1275) |

Extras:

| Questão | Sub-tópico | Modelagem | Dif. | Enunciado |
|---|---|---|---|---|
| LC 78 · Subsets | incluir/excluir | folhas da árvore de decisão são as respostas | média | [LeetCode](https://leetcode.com/problems/subsets/) |
| LC 79 · Word Search | grid com marcar/desmarcar | estado = (célula, posição na palavra); desfaz visitado ao voltar | média | [LeetCode](https://leetcode.com/problems/word-search/) |
| CSES 1624 · Chessboard and Queens | N-rainhas com casas bloqueadas | colunas e diagonais usadas; conta as folhas | fácil | [CSES](https://cses.fi/problemset/task/1624) |
| CSES 1625 · Grid Path Description | poda forte | poda quando o caminho divide o grid em dois | difícil | [CSES](https://cses.fi/problemset/task/1625) |

O LC 51 N-Queens é a versão LeetCode do CSES 1624.

## Fase 9 · Euler (módulo 10)

| Ordem | Questão | Sub-tópico | Modelagem | Dif. | Enunciado |
|---|---|---|---|---|---|
| 42 ★ | 3067 · Dominó | existência de caminho euleriano | vértice = valor 0 a 6, aresta = peça; conexo e no máximo 2 vértices de grau ímpar | fácil | [beecrowd](https://judge.beecrowd.com/pt/problems/view/3067) |
| 43 | 1671 · Código | De Bruijn | vértice = (n − 1) dígitos, aresta = n dígitos; Hierholzer gera a sequência | difícil | [beecrowd](https://judge.beecrowd.com/pt/problems/view/1671) |
| 44 | 1053 · Desenho Contínuo | carteiro chinês | Euler + emparelhar os vértices ímpares com distâncias do Floyd ([[08 - Alem da BFS - Dijkstra e Floyd]]) | difícil | [beecrowd](https://judge.beecrowd.com/pt/problems/view/1053) |

Extras de caminho euleriano:

| Questão | Sub-tópico | Modelagem | Dif. | Enunciado |
|---|---|---|---|---|
| CSES 1691 · Mail Delivery ★ | circuito euleriano não dirigido | graus pares + conexidade, Hierholzer a partir de 1 | média | [CSES](https://cses.fi/problemset/task/1691) |
| CSES 1693 · Teleporters Path | caminho euleriano dirigido 1 → n | checa in/out de 1 e n, Hierholzer em pós-ordem invertida | média | [CSES](https://cses.fi/problemset/task/1693) |
| CSES 1692 · De Bruijn Sequence | De Bruijn | vértice = n − 1 bits, aresta = acrescentar um bit | média | [CSES](https://cses.fi/problemset/task/1692) |
| LC 332 · Reconstruct Itinerary | caminho euleriano lexicográfico | adjacência ordenada, Hierholzer a partir de JFK | difícil | [LeetCode](https://leetcode.com/problems/reconstruct-itinerary/) |

Extras de Euler tour (tin/tout). O beecrowd não tem questão dedicada, mas 1135 e 3356 podem usar tin/tout para testar ancestral.

| Questão | Sub-tópico | Modelagem | Dif. | Enunciado |
|---|---|---|---|---|
| CSES 1137 · Subtree Queries ★ | subárvore como intervalo | achata pelo tin; soma da subárvore = soma no intervalo [tin, tout] com BIT | média | [CSES](https://cses.fi/problemset/task/1137) |
| CSES 1138 · Path Queries | soma raiz → v | update em v = range add em [tin, tout]; consulta = ponto em tin[v] | média | [CSES](https://cses.fi/problemset/task/1138) |
| LC 2322 · Minimum Score After Removals on a Tree | teste de ancestral + XOR de subárvore | u é ancestral de v se tin[u] ≤ tin[v] e tout[v] ≤ tout[u] | difícil | [LeetCode](https://leetcode.com/problems/minimum-score-after-removals-on-a-tree/) |

Outras opções: LC 753 Cracking the Safe (De Bruijn), LC 2097 Valid Arrangement of Pairs (caminho dirigido), CSES 1688 Company Queries II (LCA com tin/tout), CSES 1139 Distinct Colors (Euler tour + consultas offline).
