#include <bits/stdc++.h>
using namespace std;

const int BRANCO = 0, CINZA = 1, PRETO = 2;

class Solution {
    vector<vector<int>> adj;
    vector<int> cor, ordem;

    // true se achou ciclo
    bool dfs(int u) {
        cor[u] = CINZA;

        for (int v : adj[u]) {
            if (cor[v] == CINZA) return true;
            if (cor[v] == BRANCO && dfs(v)) return true;
        }

        cor[u] = PRETO;
        ordem.push_back(u);
        return false;
    }

public:
    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
        int n = numCourses;
        adj.assign(n, {});
        cor.assign(n, BRANCO);
        ordem.clear();

        for (const auto& par : prerequisites)
            adj[par[1]].push_back(par[0]);

        for (int u = 0; u < n; u++) {
            if (cor[u] == BRANCO && dfs(u)) return {};
        }

        reverse(ordem.begin(), ordem.end());
        return ordem;
    }
};

// ---- driver local, não submeter ----
int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int n, m;
    while (cin >> n >> m) {
        vector<vector<int>> pares(m, vector<int>(2));
        for (int i = 0; i < m; i++)
            cin >> pares[i][0] >> pares[i][1];

        Solution sol;
        vector<int> ordem = sol.findOrder(n, pares);
        if (ordem.empty()) cout << "[]";
        for (int i = 0; i < (int)ordem.size(); i++) {
            if (i > 0) cout << " ";
            cout << ordem[i];
        }
        cout << "\n";
    }

    return 0;
}
