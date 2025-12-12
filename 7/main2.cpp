#include <bits/stdc++.h>
#define all(a) a.begin(), a.end()
#define mp make_pair

using namespace std;

typedef long long ll;
typedef pair<int, int> pii;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);

    vector<string> mat;
    string lin;
    while (cin >> lin)
    {
        if (lin == "faruk")
            break;
        mat.push_back(lin);
    }
    int m = mat[0].size();

    vector<ll> dp(m);
    dp[find(all(mat[0]), 'S') - mat[0].begin()] = 1;
    vector<ll> dp2(m);
    int cnt = 0;
    for (int id = 1; id < mat.size(); id++) {
        fill(all(dp2), 0);
        for (int j = 0; j < m; j++) {
            if (mat[id][j] == '.')
                dp2[j] += dp[j];
            else
                dp2[j - 1] += dp[j], dp2[j + 1] += dp[j];
        }
        swap(dp, dp2);
    }

    cout << accumulate(all(dp), 0LL) << "\n";
}
