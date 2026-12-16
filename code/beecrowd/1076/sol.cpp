#include <bits/stdc++.h>
using namespace std;

const int MAXV = 50; // labirinto de no maximo 7x7 = 49 nos

vector<int> adj[MAXV];
bool visitado[MAXV];

// devolve quantos nos sao alcancaveis a partir de u
int dfs(int u){
    visitado[u] = true;
    int total = 1;

    for (int v : adj[u]) {
        if (!visitado[v]) total += dfs(v);
    }

    return total;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int t;
    cin >> t;

    while (t--) {
        int inicio, V, A;
        cin >> inicio >> V >> A;

        for (int i = 0; i < MAXV; i++) {
            adj[i].clear();
            visitado[i] = false;
        }

        for (int i = 0; i < A; i++) {
            int a, b;
            cin >> a >> b;
            adj[a].push_back(b);
            adj[b].push_back(a);
        }

        // sem ciclos, o que a DFS alcanca e uma arvore: nos - 1 arestas,
        // e cada aresta e percorrida duas vezes (ida e volta)
        int nos = dfs(inicio);
        cout << 2 * (nos - 1) << "\n";
    }

    return 0;
}
