# Módulo 07 · Componentes, flood fill e diâmetro

Aqui a BFS deixa de ser usada para medir distância e passa a ser usada para descobrir **estrutura**: quantos pedaços o grafo tem, qual o tamanho de cada um, qual a maior distância dentro dele.

## 1. Componentes: o que os livros dizem

- **Lucchesi, cap. II, seção 1 (p. 21-27).** "u e v são ligados" é relação de equivalência; as classes geram os componentes. O **Teorema 2** dá quatro caracterizações equivalentes, e as duas que importam para programar são: componente é **maximal entre os subgrafos conexos** e é **minimal entre os isolados não vazios**. "Isolado" quer dizer que nenhuma aresta sai dele, que é exatamente a condição de parada de uma BFS: a fila esvazia quando nenhuma aresta leva para fora do que já foi visitado.
- **Diestel, seção 1.4.** Componente = subgrafo conexo maximal; os componentes particionam V. O Exercício 11 do fim do capítulo pede para provar isso.
- O item (ii) do **Teorema 3** do Lucchesi, junto com o Ex. 12 (p. 45), diz que a BFS a partir de u visita exatamente o componente de u. Rodar BFS a partir de cada vértice ainda não visitado é, portanto, enumerar os componentes.

## 2. Contar componentes

```cpp
int componentes = 0;
for (int i = 0; i < L; i++)
    for (int j = 0; j < C; j++)
        if (grid[i][j] == '.' && !vis[i][j]) {
            componentes++;
            bfs(i, j);   // marca vis em todo o componente
        }
```

Custo total O(V + E), porque cada vértice é visitado por exatamente uma das BFS.

Isso é **flood fill**: o nome vem da ferramenta "balde de tinta" dos editores de imagem, que pinta toda a região conexa da mesma cor.

## 3. BFS ou DFS para flood fill?

Tanto faz para a correção. Para a prática:

- **DFS recursiva** é mais curta de escrever, mas num grid 1024×1024 toda branca a recursão chega a profundidade ~10⁶ e estoura a pilha (o limite padrão costuma ser 8 MB, e cada chamada gasta dezenas de bytes).
- **BFS** (ou DFS com pilha explícita) não tem esse problema.

Em [[1907 - Coloracao de Cenarios de Jogos]] o grid é grande, então use BFS. Em [[3061 - Manchas de Pele]] qualquer uma serve, mas mantenha o hábito.

## 4. Diâmetro de uma árvore com duas BFS

O Diestel define o diâmetro na seção 1.3: diam(G) = maior distância entre dois vértices. Num grafo geral, calcular isso exige uma BFS por vértice, O(V·(V+E)). Numa **árvore**, duas BFS bastam:

1. Escolha qualquer vértice u. Rode BFS. Seja x o vértice mais distante de u.
2. Rode BFS a partir de x. Seja y o mais distante de x.
3. diam = d(x, y).

**Por que funciona (esboço da prova).** Numa árvore o caminho entre dois vértices é único (Diestel, **Teorema 1.5.1 (ii)**). Seja a–b um caminho de comprimento máximo. Afirmação: o x do passo 1 também é extremo de algum caminho de comprimento máximo. Suponha o contrário. O caminho único u–x e o caminho a–b se encontram ou não; nos dois casos, você troca a "ponta" a ou b por x e obtém um caminho pelo menos tão longo quanto a–b, porque x foi escolhido como o mais distante de u. Escreva os dois casos com um desenho; é um exercício curto e muito bom.

O **Ex. 9 do cap. II do Lucchesi** (p. 44) pede para mostrar que **dois caminhos de comprimento máximo num grafo conexo nunca são disjuntos**. É a mesma ideia de troca de pontas, e vale fazer antes da prova acima.

O Cormen tem um exercício na seção 22.2 (3ª ed.) pedindo exatamente um algoritmo eficiente para o diâmetro de uma árvore.

**Cuidado:** em grafo com ciclo, as duas BFS **não** dão o diâmetro em geral. Monte um contraexemplo pequeno (um ciclo de 4 com uma cauda já resolve) para se convencer.

Em [[1621 - Labirinto]] o labirinto não tem ciclos, então o grafo das células livres é uma árvore e a técnica se aplica diretamente.

## 5. Raio e centro

Ainda na seção 1.3 do Diestel: rad(G) = min sobre x de max sobre y de d(x, y), e rad ≤ diam ≤ 2·rad. Numa árvore, o centro fica no meio do caminho x–y encontrado acima. Se você guardar o vetor `pai` da segunda BFS (ver [[02 - BFS classica]]), consegue andar diam/2 passos a partir de y e achar o centro sem custo extra.

## Questões deste módulo, em ordem

1. [[3061 - Manchas de Pele]]: contar componentes
2. [[1907 - Coloracao de Cenarios de Jogos]]: contar componentes num grid grande
3. [[1621 - Labirinto]]: diâmetro de árvore com duas BFS

## Leitura deste módulo

- Lucchesi, cap. II, seção 1, Teoremas 1, 2 e 3, e exercícios 9 e 12 (p. 44-45)
- Diestel, seções 1.3 (diâmetro, raio), 1.4 (componentes) e 1.5 (Teorema 1.5.1)
- Cormen, seção 22.2 (3ª ed.), exercício do diâmetro de árvore
- Flood fill no USACO Guide, ver [[Fontes e materiais]]
