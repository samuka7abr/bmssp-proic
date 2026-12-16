#include <bits/stdc++.h>
using namespace std;

vector<int> adj[101];
bool visitado[101];

void dfs(int u){
    visitado[u] = true;

    for (int v : adj[u]) {
        if (!visitado[v]) dfs(v);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int t;
    cin >> t;

    for (int caso = 1; caso <= t; caso++) {
        int n, m;
        cin >> n >> m;

        for (int i = 1; i <= n; i++) {
            adj[i].clear();
            visitado[i] = false;
        }

        for (int i = 0; i < m; i++) {
            int x, y;
            cin >> x >> y;
            adj[x].push_back(y);
            adj[y].push_back(x);
        }

        // cada DFS iniciada aqui descobre um componente novo
        int componentes = 0;
        for (int u = 1; u <= n; u++) {
            if (!visitado[u]) {
                dfs(u);
                componentes++;
            }
        }

        cout << "Caso #" << caso << ": ";
        if (componentes == 1) cout << "a promessa foi cumprida\n";
        else cout << "ainda falta(m) " << componentes - 1 << " estrada(s)\n";
    }

    return 0;
}
