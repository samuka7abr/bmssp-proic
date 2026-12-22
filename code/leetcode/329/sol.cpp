#include <bits/stdc++.h>
using namespace std;

const int dl[4] = {1, -1, 0, 0};
const int dc[4] = {0, 0, 1, -1};

class Solution {
    int m, n;
    vector<vector<int>> memo;

    int dfs(const vector<vector<int>>& matriz, int l, int c) {
        if (memo[l][c] != 0) return memo[l][c];

        int melhor = 1;
        for (int i = 0; i < 4; i++) {
            int nl = l + dl[i];
            int nc = c + dc[i];

            if (nl < 0 || nl >= m || nc < 0 || nc >= n) continue;
            if (matriz[nl][nc] <= matriz[l][c]) continue;

            melhor = max(melhor, 1 + dfs(matriz, nl, nc));
        }

        // guarda o resultado depois de explorar os vizinhos
        return memo[l][c] = melhor;
    }

public:
    int longestIncreasingPath(vector<vector<int>>& matriz) {
        if (matriz.empty()) return 0;
        m = matriz.size();
        n = matriz[0].size();
        memo.assign(m, vector<int>(n, 0));

        int resposta = 0;
        for (int l = 0; l < m; l++)
            for (int c = 0; c < n; c++)
                resposta = max(resposta, dfs(matriz, l, c));

        return resposta;
    }
};

// ---- driver local, não submeter ----
int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int m, n;
    while (cin >> m >> n) {
        vector<vector<int>> matriz(m, vector<int>(n));
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                cin >> matriz[i][j];

        Solution sol;
        cout << sol.longestIncreasingPath(matriz) << "\n";
    }

    return 0;
}
