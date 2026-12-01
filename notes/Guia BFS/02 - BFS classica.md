# Módulo 02 · BFS clássica

Este é o módulo que sustenta todos os outros. Se você entender **por que** a BFS devolve distâncias mínimas, as variações (multi-fonte, 0-1, espaço de estados) deixam de ser truques e viram consequências.

## 1. A ideia em uma imagem

Jogue uma pedra num lago a partir do vértice u. A primeira onda atinge os vizinhos de u (distância 1). A segunda atinge os vizinhos deles que ainda não foram tocados (distância 2). E assim por diante. A BFS é só a forma de simular essas ondas, uma camada por vez, usando uma fila.

## 2. O teorema que é o algoritmo (Lucchesi, cap. II, Teorema 3, p. 27-28)

O Lucchesi não fala em "fila" nem em "BFS", mas o Teorema 3 é exatamente ela. Defina:

- S₀ = {u}
- Sₖ = Adj(Sₖ₋₁) \ S≤ₖ₋₁, para k > 0 (os vizinhos da camada anterior que ainda não apareceram)

Então:

1. Sₖ é **exatamente** o conjunto dos vértices a distância k de u.
2. Existe ℓ < |VG| tal que S₀, ..., Sℓ são não vazios e Sℓ₊₁ = Sℓ₊₂ = ... = ∅.

A prova é por indução em k e tem as duas inclusões. Leia com calma, porque é o argumento que você vai reutilizar mentalmente em toda variação:

- **Dₖ ⊆ Sₖ.** Se v está a distância k, o penúltimo vértice de um passeio mínimo está a distância k−1, logo (por indução) está em Sₖ₋₁. Então v ∈ Adj(Sₖ₋₁). E v não pode estar em S≤ₖ₋₁, porque senão estaria a distância menor que k.
- **Sₖ ⊆ Dₖ.** Se v ∈ Sₖ, ele tem um vizinho v' ∈ Sₖ₋₁, que por indução está a distância k−1. Então existe passeio de comprimento k até v, e v não estava em nenhuma camada anterior, logo sua distância não é menor que k.

O item (ii) diz que o processo termina em menos de |V| camadas: cada camada não vazia gasta pelo menos um vértice novo.

**Exercícios do Lucchesi para fazer agora (cap. II, p. 44-45):**

- **Ex. 10.** Mostre que dá no mesmo trocar S≤ₖ₋₁ por Sₖ₋₁ ∪ Sₖ₋₂. Tradução para código: para saber se um vizinho é novo, basta olhar as **duas últimas** camadas. Esse fato é o que garante que a fila da BFS só tem dois valores de distância ao mesmo tempo.
- **Ex. 11.** Dadas as camadas, esboce um algoritmo eficiente que devolve um caminho mínimo de u até um vértice dado. Isso é o vetor `pai` da seção 5 deste módulo. Tente sozinho antes de olhar.
- **Ex. 12.** O que se pode dizer do grafo G[S≤ℓ]? (Pense: quem são os vértices alcançáveis a partir de u?)
- **Ex. 16.** Como determinar eficientemente a **cintura** (menor circuito) de um grafo? Dica: BFS a partir de cada vértice, procurando a primeira aresta que fecha ciclo.

## 3. O mesmo resultado no Diestel

O Diestel também usa camadas sem dar nome de algoritmo. Na prova da **Proposição 1.3.3** (seção 1.3) ele fixa um vértice central z e define Dᵢ = vértices a distância i de z, e afirma que "todo vértice de Dᵢ₊₁ é vizinho de algum vértice de Dᵢ" deixando um "(why?)" para o leitor. Responder esse "por quê" é provar meia indução do Teorema 3 do Lucchesi. Faça.

Outro ponto bom do Diestel, na seção 1.5: ele define **árvore normal** (as pontas de todo T-caminho em G são comparáveis na ordem da árvore) e mostra no Exercício 29 que as árvores de busca em profundidade (DFS) são normais. Compare com a árvore de BFS:

| Árvore | Arestas de G fora da árvore ligam... |
|---|---|
| DFS (árvore normal, Diestel 1.5) | um vértice a um ancestral dele |
| BFS | vértices da mesma camada ou de camadas vizinhas: \|d(x) − d(y)\| ≤ 1 |

Essa segunda linha é o Lema 22.1 do Cormen (abaixo) disfarçado. Prove você mesmo: se xy é aresta, d(y) ≤ d(x) + 1 e d(x) ≤ d(y) + 1.

## 4. A versão algorítmica (Cormen, seção 22.2 na 3ª ed. / 20.2 na 4ª ed.)

O Cormen pinta os vértices: **branco** (não descoberto), **cinza** (na fila, descoberto mas com vizinhos ainda não examinados) e **preto** (processado). Cada vértice guarda `d` (distância) e `π` (pai). A fila contém exatamente os vértices cinza.

A sequência de lemas da prova de correção é a melhor coisa do capítulo. Leia nesta ordem:

1. **Lema 22.1.** Para toda aresta (u, v): δ(s, v) ≤ δ(s, u) + 1. Desigualdade triangular.
2. **Lema 22.2.** Ao final, v.d ≥ δ(s, v) para todo v. A BFS nunca subestima.
3. **Lema 22.3.** Em qualquer momento, se a fila é ⟨v₁, ..., vᵣ⟩, então vᵣ.d ≤ v₁.d + 1 e vᵢ.d ≤ vᵢ₊₁.d. **A fila está ordenada e tem no máximo dois valores de distância.** Esse é o invariante que você vai quebrar e consertar no [[06 - BFS 0-1]].
4. **Corolário 22.4.** Quem entra antes na fila tem d menor ou igual.
5. **Teorema 22.5.** A BFS descobre todo vértice alcançável e termina com v.d = δ(s, v).
6. **Lema 22.6.** Os ponteiros π formam uma árvore de caminhos mínimos (árvore de BFS).

Na 4ª edição o capítulo virou 20 e os resultados aparecem na mesma ordem, como 20.1 a 20.6.

Também vale o exercício dos lutadores (*babyfaces* e *heels*) da seção 22.2: é testar bipartição com BFS. Junte com a Proposição 1.6.1 do Diestel (bipartido ⇔ sem ciclo ímpar) e com o Exercício 4 do cap. II do Lucchesi.

## 5. Código de referência

Esta é a versão do repositório (`code/algorithms/bfs.cpp`) com o vetor de pais para reconstruir o caminho, que é a resposta do Ex. 11 do Lucchesi:

```cpp
#include <bits/stdc++.h>
using namespace std;

const int maxn = 1e5 + 5;

vector<int> adj[maxn];
int dist[maxn], pai[maxn];

void bfs(int origem, int n) {
    for (int i = 1; i <= n; i++) dist[i] = -1, pai[i] = -1;
    queue<int> fila;
    dist[origem] = 0;
    fila.push(origem);
    while (!fila.empty()) {
        int u = fila.front();
        fila.pop();
        for (int v : adj[u]) {
            if (dist[v] != -1) continue;
            dist[v] = dist[u] + 1;
            pai[v] = u;
            fila.push(v);
        }
    }
}

vector<int> caminho(int destino) {
    vector<int> c;
    for (int v = destino; v != -1; v = pai[v]) c.push_back(v);
    reverse(c.begin(), c.end());
    return c;
}
```

**Complexidade.** Cada vértice entra na fila no máximo uma vez, e a lista de cada vértice é percorrida uma vez: O(V + E) com lista de adjacência, O(V²) com matriz.

## 6. As três armadilhas que mais derrubam

1. **Marcar visitado ao desenfileirar em vez de ao enfileirar.** Funciona, mas o mesmo vértice pode entrar na fila várias vezes, e em grids grandes isso estoura memória ou tempo. Marque (`dist[v] = ...`) no momento em que enfileira. O Cormen faz isso quando pinta de cinza.
2. **Não resetar `dist` entre casos de teste.** Quase toda questão do Beecrowd tem vários casos. Reset é O(V) por caso, então está tudo bem.
3. **Confundir "não alcançável" com distância 0.** Use −1 (ou `inf`) como sentinela e trate na saída.

## 7. Padrão "duas BFS somadas"

Quando o caminho precisa passar por um ponto intermediário obrigatório (entrada → queijo → saída), o caminho mínimo é a concatenação de dois caminhos mínimos independentes: d(entrada, queijo) + d(queijo, saída). Não existe interação entre as duas metades, porque nada impede de repetir vértices. É o caso de [[1799 - O Rato no Labirinto]]. A pergunta que você deve se fazer: "se o caminho não pudesse repetir vértices, isso ainda valeria?" (Não, e o problema ficaria muito mais difícil.)

## 8. Checklist antes de codar

- [ ] Sei quem é vértice e quem é aresta.
- [ ] Todas as arestas têm o mesmo custo. Se não, vá para [[06 - BFS 0-1]] ou [[08 - Alem da BFS - Dijkstra e Floyd]].
- [ ] Sei o número máximo de vértices (tamanho do `dist`).
- [ ] Sei o que imprimir quando o destino é inalcançável.
- [ ] Reseto tudo entre casos.

## Questões deste módulo

- [[1799 - O Rato no Labirinto]], duas BFS somadas
- Todas as do [[03 - BFS em grid e grafos implicitos]] são aplicação direta deste módulo

## Leitura deste módulo

- Lucchesi, cap. II, seção 1 (p. 21-28), Teorema 3, e exercícios 10, 11, 12, 15 e 16 (p. 44-45). Notas: [[Lucchesi cap II - Conexidade e Separacao]]
- Diestel, seção 1.3 (prova da Prop. 1.3.3), seção 1.5 (árvores normais, Ex. 29) e seção 1.6 (Prop. 1.6.1)
- Cormen, seção 22.2 (3ª ed.) / 20.2 (4ª ed.)
- Vídeos e slides em [[Fontes e materiais]]
