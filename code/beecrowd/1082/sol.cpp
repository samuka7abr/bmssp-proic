#include <bits/stdc++.h>
using namespace std;

bool adj[26][26];
bool visitado[26];
int V;

// visita tudo que e alcancavel a partir de u e guarda em comp
void dfs(int u, vector<int>& comp){
    visitado[u] = true;
    comp.push_back(u);

    for (int v = 0; v < V; v++) {
        if (adj[u][v] && !visitado[v]) dfs(v, comp);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int n;
    cin >> n;

    for (int caso = 1; caso <= n; caso++) {
        int E;
        cin >> V >> E;

        memset(adj, false, sizeof(adj));
        memset(visitado, false, sizeof(visitado));

        for (int i = 0; i < E; i++) {
            char a, b;
            cin >> a >> b;
            adj[a - 'a'][b - 'a'] = true;
            adj[b - 'a'][a - 'a'] = true;
        }

        cout << "Case #" << caso << ":\n";

        int componentes = 0;
        for (int u = 0; u < V; u++) {
            if (visitado[u]) continue;

            vector<int> comp;
            dfs(u, comp);
            sort(comp.begin(), comp.end());

            for (int v : comp) cout << (char)('a' + v) << ',';
            cout << '\n';
            componentes++;
        }

        cout << componentes << " connected components\n\n";
    }

    return 0;
}
