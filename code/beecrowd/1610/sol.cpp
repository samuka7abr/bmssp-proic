#include <bits/stdc++.h>
using namespace std;

const int MAXN = 10001;
const int BRANCO = 0, CINZA = 1, PRETO = 2;

vector<int> adj[MAXN];
int cor[MAXN];

// true se existe ciclo alcancavel a partir de u.
// cinza = esta na pilha de recursao agora; chegar num cinza fecha um ciclo
bool dfs(int u){
    cor[u] = CINZA;

    for (int v : adj[u]) {
        if (cor[v] == CINZA) return true;
        if (cor[v] == BRANCO && dfs(v)) return true;
    }

    cor[u] = PRETO;
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int t;
    cin >> t;

    while (t--) {
        int n, m;
        cin >> n >> m;

        for (int i = 1; i <= n; i++) {
            adj[i].clear();
            cor[i] = BRANCO;
        }

        for (int i = 0; i < m; i++) {
            int a, b;
            cin >> a >> b;
            adj[a].push_back(b);
        }

        bool ciclo = false;
        for (int u = 1; u <= n && !ciclo; u++) {
            if (cor[u] == BRANCO) ciclo = dfs(u);
        }

        cout << (ciclo ? "SIM" : "NAO") << "\n";
    }

    return 0;
}
