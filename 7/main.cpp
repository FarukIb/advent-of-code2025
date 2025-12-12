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

    vector<long> beams = {find(all(mat[0]), 'S') - mat[0].begin()};
    vector<long> neww;
    int cnt = 0;
    for (int id = 1; id < mat.size(); id++) {
        neww.clear();
        for (auto j : beams)
        {
            if (mat[id][j] == '^')
                neww.push_back(j - 1), neww.push_back(j + 1), cnt++;
            else
                neww.push_back(j);
        }
        sort(all(neww));
        neww.erase(unique(all(neww)), neww.end());
        swap(neww, beams);
    }

    cout << cnt << "\n";
}
