#include <bits/stdc++.h>
#define all(a) a.begin(), a.end()
#define mp make_pair

using namespace std;

typedef long long ll;
typedef pair<int, int> pii;

struct ufds {
    vector<int> arr, siz;
    ufds() {}
    ufds(int n) {
        arr.resize(n + 1);
        siz.resize(n + 1);
        iota(all(arr), 0);
        fill(all(siz), 1);
    }

    int find(int x) {
        if (arr[x] == x)
            return x;
        return arr[x] = find(arr[x]);
    }

    void merge(int x, int y) {
        siz[find(y)] += siz[find(x)];
        arr[find(x)] = find(y);
    }
};

ll dist(array<ll, 3> a, array<ll, 3> b) {
    ll out = 0;
    for (int i = 0; i < 3; i++)
        out += (a[i] - b[i]) * (a[i] - b[i]);
    return out;
}

const int num_ite = 1000;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);

    vector<array<ll, 3> > points;
    array<ll, 3> inp; char junk;
    while (cin >> inp[0] >> junk >> inp[1] >> junk >> inp[2]) {
        if (inp[0] == -1)
            break;
        points.push_back(inp);
    }
    vector<pair<ll, pii> > dists;
    for (int i = 0; i < points.size(); i++)
        for (int j = i + 1; j < points.size(); j++)
            dists.emplace_back(dist(points[i], points[j]), mp(i, j));
    sort(all(dists));
    int iteLeft = num_ite; int pnt = 0;
    ufds f(points.size());
    while (iteLeft > 0) {
        pii toConnect = dists[pnt++].second;
        iteLeft--;
        if (f.find(toConnect.first) == f.find(toConnect.second))
            continue;
        f.merge(toConnect.first, toConnect.second);
    }

    vector<ll> allSizes;
    vector<bool> added(points.size());
    for (int i = 0; i < points.size(); i++) {
        if (added[f.find(i)])
            continue;
        added[f.find(i)] = true;
        allSizes.push_back(f.siz[f.find(i)]);
    }
    sort(all(allSizes), greater<ll>());
    cout << allSizes[0] * allSizes[1] * allSizes[2] << "\n";
}