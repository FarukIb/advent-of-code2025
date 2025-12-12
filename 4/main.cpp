#include <bits/stdc++.h>
#define all(a) a.begin(), a.end()
#define mp make_pair

using namespace std;

typedef long long ll;
typedef pair<int, int> pii;


bool checkOk(vector<string> &grid, int i, int j) {
    if (grid[i][j] != '@')
        return false;
    int count = 0;
    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            if (dx == dy and dx == 0)
                continue;
            int ni = i + dx, nj = j + dy;
            if (ni < 0 || nj < 0 || ni >= grid.size() || nj >= grid[0].size())     
                continue;
            if (grid[ni][nj] == '@')
                count++;
        }
    }
    return count < 4;
}

int removeAll(vector<string> &grid) {
    int n = grid.size(), m = grid[0].size();
    int out = 0;
    for (int i = 0; i < n; i++) 
        for (int j = 0; j < m; j++)
            if (checkOk(grid, i, j))
                grid[i][j] = '.', out++;
    return out;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);

    vector<string> grid;
    string row;
    while (cin >> row) {
        if (row == "faruk")
            break;
        grid.push_back(row);
    }

    int out = 0;
    while (1) {
        int num = removeAll(grid);
        if (num == 0)
            break;
        out += num;
    }
    cout << out << "\n";
}
/*
..@@.@@@@.
@@@.@.@.@@
@@@@@.@.@@
@.@@@@..@.
@@.@@@@.@@
.@@@@@@@.@
.@.@.@.@@@
@.@@@.@@@@
.@@@@@@@@.
@.@.@@@.@.
*/