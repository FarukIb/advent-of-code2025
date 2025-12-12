#include <bits/stdc++.h>
#define all(a) a.begin(), a.end()
#define mp make_pair

using namespace std;

typedef long long ll;
typedef pair<int, int> pii;

map<string, vector<string> > adj;

vector<string> topo;
set<string> vis;
void dfs(string s) {
    vis.insert(s);
    for (auto to : adj[s])
        if (!vis.count(to))
            dfs(to);
    topo.push_back(s);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);

    string line;
    while (getline(cin, line)) {
        if (line == "faruk")
            break;
        vector<string> words;
        string curr = "";
        line += ' ';
        for (int i = 0; i < line.size(); i++) {
            if (line[i] == ' ')
                words.push_back(curr), curr = "";
            else
                curr += line[i];
        }

        string from = words[0];
        from.pop_back();

        for (int i = 1; i < words.size(); i++)
            adj[from].push_back(words[i]);
    }

    dfs("svr");

    vector<map<string, ll>> dp(4);
    dp[0]["out"] = 1;
    for (int i = 0; i < topo.size(); i++)
    {
        for (int mask = 0; mask < 4; mask++) {
            for (string to : adj[topo[i]])
                dp[mask][topo[i]] += dp[mask][to];
            
            if (topo[i] == "dac" and (mask & 1)) {
                for (string to : adj[topo[i]])
                     dp[mask][topo[i]] += dp[mask ^ 1][to];
            }
            if (topo[i] == "fft" and (mask & 2)) {
                for (string to : adj[topo[i]])
                    dp[mask][topo[i]] += dp[mask ^ 2][to];
            }
        }
    }

    cout << dp[3]["svr"] << "\n";
}
