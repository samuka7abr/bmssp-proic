#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100001;
const int MOD = 1000000007;

int n, m;
vector<int> adj[MAXN];
// memo[v] = numero de caminhos de v ate n, -1 se ainda nao calculou
int memo[MAXN];

// o grafo nao tem ciclo, entao um vertice nunca depende dele mesmo
int dfs(int v){
    if (v == n) return 1;
    if (memo[v] != -1) return memo[v];

    int total = 0;
    for (int filho : adj[v]) {
        total = (total + dfs(filho)) % MOD;
    }

    return memo[v] = total;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> n >> m;
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
    }

    memset(memo, -1, sizeof(memo));

    cout << dfs(1) << "\n";

    return 0;
}
