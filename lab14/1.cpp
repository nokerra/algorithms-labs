#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

void solveKnapsack() {
    int n, W, V;
    cout << "Кол-во предметов, макс. вес и макс. объём: ";
    cin >> n >> W >> V;
    vector<int> w(n), v(n), c(n);
    for (int i = 0; i < n; ++i) {
        cout << "Предмет " << i << " (вес, объём, ценность): ";
        cin >> w[i] >> v[i] >> c[i];
    }
    vector<vector<vector<int>>> dp(n + 1, vector<vector<int>>(W + 1, vector<int>(V + 1, 0)));
    for (int i = 1; i <= n; ++i) {
        for (int j = 0; j <= W; ++j) {
            for (int k = 0; k <= V; ++k) {
                dp[i][j][k] = dp[i - 1][j][k];
                if (w[i - 1] <= j && v[i - 1] <= k) {
                    dp[i][j][k] = max(dp[i][j][k], dp[i - 1][j - w[i - 1]][k - v[i - 1]] + c[i - 1]);
                }
            }
        }
    }
    cout << "Макс. ценность: " << dp[n][W][V] << "\nВыбранные предметы: ";
    int cw = W, cv = V;
    vector<int> res;
    for (int i = n; i > 0; --i) {
        if (dp[i][cw][cv] != dp[i - 1][cw][cv]) {
            res.push_back(i - 1);
            cw -= w[i - 1];
            cv -= v[i - 1];
        }
    }
    reverse(res.begin(), res.end());
    for (int idx : res) cout << idx << " ";
    cout << "\nТаблица ДП (срез при макс. объёме V=" << V << "):\n";
    for (int i = 0; i <= n; ++i) {
        for (int j = 0; j <= W; ++j) cout << dp[i][j][V] << "\t";
        cout << "\n";
    }
}

void solveLCS() {
    string X, Y;
    int gap;
    cout << "\nСтрока X: "; cin >> X;
    cout << "Строка Y: "; cin >> Y;
    cout << "Штраф за пропуск (например 1): "; cin >> gap;
    int m = X.size(), n = Y.size();
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
    for (int i = 1; i <= m; ++i) dp[i][0] = -i * gap;
    for (int j = 1; j <= n; ++j) dp[0][j] = -j * gap;
    for (int i = 1; i <= m; ++i) {
        for (int j = 1; j <= n; ++j) {
            int match = dp[i - 1][j - 1] + (X[i - 1] == Y[j - 1] ? 2 : -1);
            int del = dp[i - 1][j] - gap;
            int ins = dp[i][j - 1] - gap;
            dp[i][j] = max({match, del, ins});
        }
    }
    string lcs = "";
    int i = m, j = n;
    while (i > 0 && j > 0) {
        int score = (X[i - 1] == Y[j - 1] ? 2 : -1);
        if (dp[i][j] == dp[i - 1][j - 1] + score) {
            if (X[i - 1] == Y[j - 1]) lcs = X[i - 1] + lcs;
            --i; --j;
        } else if (dp[i][j] == dp[i - 1][j] - gap) {
            --i;
        } else {
            --j;
        }
    }
    cout << "Итоговый счёт LCS: " << dp[m][n] << "\nОбщая подпоследовательность: " << lcs << "\nТаблица ДП:\n";
    for (int r = 0; r <= m; ++r) {
        for (int c = 0; c <= n; ++c) cout << dp[r][c] << "\t";
        cout << "\n";
    }
}

int main() {
    setlocale(LC_ALL, "Russian");
    solveKnapsack();
    solveLCS();
    return 0;
}
