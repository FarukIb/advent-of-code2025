// idea is that if you just compress the coordinates of the
// polygon you can do a dfs to determine which cells are not inside the polygon
// then just 2D prefix sums to determine in o(1) if a rectangle is completely inside
// probably could work without the 2d prefix sums
#include <bits/stdc++.h>
#define all(a) a.begin(), a.end()
#define mp make_pair

using namespace std;

typedef long long ll;
typedef pair<ll, ll> pii;

map<ll, ll> compress(vector<pii> cords) {
    vector<ll> all_vals;
    for (int i = 0; i < cords.size(); i++)
        all_vals.push_back(cords[i].first), all_vals.push_back(cords[i].second);
    sort(all(all_vals));
    all_vals.erase(unique(all(all_vals)), all_vals.end());
    map<ll, ll> out; ll cnt = 1;
    for (auto i : all_vals)
        out[i] = cnt++;
    return out;
} 

//
void markOutside(int si, int sj,
                 vector<vector<bool>> &outside,
                 vector<vector<ll>> &borderGrid) {
    int n = outside.size();
    int m = outside[0].size();

    vector<pii> dirs = {mp(0, 1), mp(1, 0), mp(-1, 0), mp(0, -1)};

    stack<pii> st;
    st.push({si, sj});
    outside[si][sj] = true;

    while (!st.empty()) {
        auto [i, j] = st.top();
        st.pop();

        for (auto [dx, dy] : dirs) {
            int ni = i + dx, nj = j + dy;
            if (ni < 0 || nj < 0 || ni >= n || nj >= m) continue;
            if (borderGrid[ni][nj] || outside[ni][nj]) continue;
            outside[ni][nj] = true;
            st.push({ni, nj});
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);

    vector<vector<ll> > grid;
    vector<pii> coords;
    char c; pii a;
    ll maxx = 0, maxy = 0, miny = 1e9, minx = 1e9;
    while (cin >> a.first >> c >> a.second) {
        if (a.first == -1)
            break;
        coords.push_back(a);
    }
    map<ll, ll> cmprs = compress(coords);

    // Colouring polygon edges
    grid = vector<vector<ll> >(cmprs.size() + 2, vector<ll>(cmprs.size() + 2));
    for (int i = 0; i < coords.size(); i++) {
        pii nxt = coords[(i + 1LL) % coords.size()];
        nxt.first = cmprs[nxt.first], nxt.second = cmprs[nxt.second];
        pii me = coords[i];
        me.first = cmprs[me.first], me.second = cmprs[me.second];
        if (me.first + me.second > nxt.first + nxt.second)
            swap(me, nxt);
        grid[me.first][me.second] = true;
        while (nxt != me) {
            if (me.first < nxt.first)
                me.first++;
            else
                me.second++;
            grid[me.first][me.second] = 1;
        }
    }

    // colour everything outside, 0 0 is guaranteed to be outside by construction of compressed polygon edges
    vector<vector<bool> > tempGrid = vector<vector<bool> > (cmprs.size() + 2, vector<bool>(cmprs.size() + 2));
    markOutside(0, 0, tempGrid, grid);
    for (int i = 0; i < grid.size(); i++)
        for (int j = 0; j < grid[0].size(); j++)
            if (!tempGrid[i][j])
                grid[i][j] = 1;

    for (int i = 0; i < grid.size(); i++) {
        for (int j = 0; j < grid[0].size(); j++){
            if (i)
                grid[i][j] += grid[i - 1][j];
            if (j)
                grid[i][j] += grid[i][j - 1];
            if (i and j)
                grid[i][j] -= grid[i - 1][j - 1];
        }
    }


    ll area = 1;
    for (int i = 0; i < coords.size(); i++)
    {
        for (int j = i + 1; j < coords.size(); j++)
        {
            bool ok = true;
            int x1 = cmprs[min(coords[i].first, coords[j].first)], x2 = cmprs[max(coords[i].first, coords[j].first)];
            int y1 = cmprs[min(coords[i].second, coords[j].second)], y2 = cmprs[max(coords[i].second, coords[j].second)];
            int sum = grid[x2][y2] - grid[x2][y1 - 1] - grid[x1 - 1][y2] + grid[x1 - 1][y1 - 1];
            if (sum == (x2 - x1 + 1) * (y2 - y1 + 1)) // edit this condition to make it work for the first part
                area = max(area, (1 + abs(coords[i].first - coords[j].first)) * (1 + abs(coords[i].second - coords[j].second)));
        }
    }
    cout << area << "\n";
}