#include <bits/stdc++.h>
#define all(a) a.begin(), a.end()
#define mp make_pair

using namespace std;

typedef long long ll;
typedef pair<int, int> pii;

const int INF = 1e9;

pii extractFinState(string x) {
    int id1 = 0, id2 = find(all(x), ']') - x.begin();
    int out = 0;
    for (int id = id1 + 1, pow = 0; id < id2; id++, pow++) 
        if (x[id] == '#')
            out += (1 << pow);
    return mp(out, id2 - 1);
}

vector<int> getStateChanges(string x) {
    vector<int> startIdxs, endIdxs;
    for (int i = 0; i < x.size(); i++) {
        if (x[i] == '(')
            startIdxs.push_back(i);
        if (x[i] == ')')
            endIdxs.push_back(i);
    }

    vector<int> ops;
    for (int id = 0; id < startIdxs.size(); id++) {
        int l = startIdxs[id] + 1, r = endIdxs[id];
        vector<int> commas = {l - 1};
        for (int i = l; i < r; i++)
            if (x[i] == ',')
                commas.push_back(i);
        commas.push_back(r);
        int op = 0;
        for (int i = 0; i < commas.size() - 1; i++)     
            op += 1 << stoi(x.substr(commas[i] + 1, commas[i] - commas[i + 1] - 1));
        ops.push_back(op);
    }
    return ops;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);

    string line;
    int finOut = 0;
    while (getline(cin, line)) {
        if (line == "faruk")
            break;
        auto [goalState, n] = extractFinState(line);
        vector<int> ops = getStateChanges(line);
        
        vector<int> dist(1 << n, INF);
        dist[0] = 0;
        queue<int> q; q.push(0);
        while (!q.empty() && dist[goalState] == INF) {
            int c = q.front(); q.pop();
            for (int op : ops) {
                int neww = c ^ op;
                if (dist[neww] != INF)
                    continue;
                dist[neww] = dist[c] + 1;
                q.push(neww);
            }
        }

        finOut += dist[goalState];
    }

    cout << finOut << "\n";
}
