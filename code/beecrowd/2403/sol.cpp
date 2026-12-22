#include <bits/stdc++.h>
using namespace std;

const int MAXN = 50001;

vector<int> adj[MAXN];
int grau[MAXN]; // quantas tarefas ainda faltam antes de cada uma

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int n, m;
    cin >> n >> m;

    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        grau[b]++;
    }

    // min-heap: entre as tarefas liberadas sai a de menor indice
    priority_queue<int, vector<int>, greater<int>> livres;
    for (int u = 0; u < n; u++) {
        if (grau[u] == 0) livres.push(u);
    }

    vector<int> ordem;
    while (!livres.empty()) {
        int u = livres.top();
        livres.pop();
        ordem.push_back(u);

        for (int v : adj[u]) {
            grau[v]--;
            if (grau[v] == 0) livres.push(v);
        }
    }

    // quem esta num ciclo (ou depende dele) nunca chega a grau 0
    if ((int)ordem.size() < n) {
        cout << "*\n";
    } else {
        for (int u : ordem) cout << u << "\n";
    }

    return 0;
}
