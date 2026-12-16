#include <bits/stdc++.h>
using namespace std;

const int dl[4] = {1, -1, 0, 0};
const int dc[4] = {0, 0, 1, -1};

int H, L;
int grid[200][200];
bool visitado[200][200];

// DFS com pilha explicita: uma regiao pode ter 40000 celulas,
// fundo demais para a recursao em alguns juizes
int dfs(int li, int ci){
    int cor = grid[li][ci];
    int tamanho = 0;

    stack<pair<int, int>> pilha;
    visitado[li][ci] = true;
    pilha.push(make_pair(li, ci));

    while (!pilha.empty()) {
        int l = pilha.top().first;
        int c = pilha.top().second;
        pilha.pop();
        tamanho++;

        for (int i = 0; i < 4; i++) {
            int nl = l + dl[i];
            int nc = c + dc[i];

            if (nl < 0 || nl >= H || nc < 0 || nc >= L) continue;
            if (visitado[nl][nc] || grid[nl][nc] != cor) continue;

            visitado[nl][nc] = true;
            pilha.push(make_pair(nl, nc));
        }
    }

    return tamanho;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> H >> L;
    for (int l = 0; l < H; l++)
        for (int c = 0; c < L; c++)
            cin >> grid[l][c];

    // o buraco (0) entra como uma cor qualquer: pintar os buracos com
    // uma cor nova deixa cada regiao de buracos como uma area separada
    int menor = INT_MAX;
    for (int l = 0; l < H; l++)
        for (int c = 0; c < L; c++)
            if (!visitado[l][c]) menor = min(menor, dfs(l, c));

    cout << menor << "\n";

    return 0;
}
