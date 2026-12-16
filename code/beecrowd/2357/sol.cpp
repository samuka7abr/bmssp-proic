#include <bits/stdc++.h>
using namespace std;

const int MAXN = 10001;

// adj[u] guarda pares (vizinho, id da aresta)
vector<pair<int, int>> adj[MAXN];
bool visitado[MAXN];

// true se a DFS a partir de u encontra um ciclo.
// pula so a aresta pela qual chegou (pelo id, nao pelo vertice),
// assim aresta repetida e laco contam como ciclo
bool dfs(int u, int arestaPai){
    visitado[u] = true;

    for (auto [v, id] : adj[u]) {
        if (id == arestaPai) continue;
        if (visitado[v]) return true;
        if (dfs(v, id)) return true;
    }

    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int n, m;
    while (cin >> n >> m) {
        for (int i = 1; i <= n; i++) {
            adj[i].clear();
            visitado[i] = false;
        }

        for (int i = 0; i < m; i++) {
            int a, b;
            cin >> a >> b;
            adj[a].push_back(make_pair(b, i));
            adj[b].push_back(make_pair(a, i));
        }

        bool ciclo = false;
        for (int u = 1; u <= n && !ciclo; u++) {
            if (!visitado[u]) ciclo = dfs(u, -1);
        }

        cout << (ciclo ? "Inseguro" : "Seguro") << "\n";
    }

    return 0;
}
