// uses way too much memory so it doesnt work

#include <bits/stdc++.h>
#include <thread>
#include <mutex>
#include <atomic>
#include <numeric>
#define all(a) a.begin(), a.end()
#define mp make_pair

using namespace std;

typedef long long ll;
typedef pair<int,int> pii;

struct custom_hash {
    static uint64_t splitmix64(uint64_t x) {
        // http://xorshift.di.unimi.it/splitmix64.c
        x += 0x9e3779b97f4a7c15;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
        x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
        return x ^ (x >> 31);
    }

    size_t operator()(uint64_t x) const {
        static const uint64_t FIXED_RANDOM = chrono::steady_clock::now().time_since_epoch().count();
        return splitmix64(x + FIXED_RANDOM);
    }
};

const int INF = 1e9;

vector<int> extractFinState(const string &x) {
    int l = find(all(x), '{') - x.begin();
    int r = find(all(x), '}') - x.begin();
    vector<int> out;
    vector<int> commas = {l};
    for (int i = l; i < r; i++)
        if (x[i] == ',') commas.push_back(i);
    commas.push_back(r);
    for (int i = 0; i < (int)commas.size() - 1; i++) {
        int start = commas[i] + 1;
        int len = commas[i+1] - commas[i] - 1;
        out.push_back(stoi(x.substr(start, len)));
    }
    return out;
}

vector<vector<int>> getStateChanges(const string &x) {
    vector<int> startIdxs, endIdxs;
    for (int i = 0; i < (int)x.size(); i++) {
        if (x[i] == '(') startIdxs.push_back(i);
        if (x[i] == ')') endIdxs.push_back(i);
    }
    vector<vector<int>> ops;
    for (int id = 0; id < (int)startIdxs.size(); id++) {
        int l = startIdxs[id] + 1, r = endIdxs[id];
        vector<int> commas = {l-1};
        for (int i = l; i < r; i++)
            if (x[i] == ',') commas.push_back(i);
        commas.push_back(r);
        vector<int> op;
        for (int i = 0; i < (int)commas.size() - 1; i++) {
            int start = commas[i] + 1;
            int len = commas[i+1] - commas[i] - 1;
            op.push_back(stoi(x.substr(start, len)));
        }
        ops.push_back(op);
    }
    return ops;
}

ll encodeState(const vector<int> &state, const vector<int> &goalState) {
    ll code = 0;
    ll multiplier = 1;
    for (int i = 0; i < (int)state.size(); i++) {
        code += state[i] * multiplier;
        multiplier *= (goalState[i] + 1); // base for digit i
    }
    return code;
}

void decodeState(ll code, const vector<int> &goalState, vector<int> &state) {
    for (int i = 0; i < (int)state.size(); i++) {
        int base = goalState[i] + 1;
        state[i] = code % base;
        code /= base;
    }
}

int meetInMiddle(const vector<int> &goalState, const vector<vector<int>> &ops) {
    queue<pair<ll, bool>> q;
    unordered_map<ll, ll, custom_hash> visBegSide, visGoalSide;

    visGoalSide[encodeState(goalState, goalState)] = 0;
    q.push({encodeState(goalState, goalState), true});

    vector<int> start(goalState.size());
    visBegSide[0] = 0;
    q.push({0, false});

    vector<int> next(goalState.size());
    while (!q.empty()) {
        auto [state, from] = q.front(); q.pop();

        if (!from) {    // forward BFS
            int d = visBegSide[state];
            for (const auto &op : ops) {
                ll nextCode = state;
                decodeState(nextCode, goalState, next);

                bool ok = true;
                for (int i : op) {
                    next[i]++;
                    if (next[i] > goalState[i]) ok = false;
                }
                if (!ok) continue;
                nextCode = encodeState(next, goalState);
                if (visBegSide.count(nextCode)) continue;
                if (visGoalSide.count(nextCode)) return d + 1 + visGoalSide[nextCode];
                visBegSide[nextCode] = d + 1;
                q.push({nextCode, false});
            }
        }
        else {          // backward BFS
            int d = visGoalSide[state];
            for (const auto &op : ops) {
                ll nextCode = state;
                decodeState(nextCode, goalState, next);

                bool ok = true;
                for (int i : op) {
                    next[i]--;
                    if (next[i] < 0) ok = false;
                }
                if (!ok) continue;
                nextCode = encodeState(next, goalState);
                if (visGoalSide.count(nextCode)) continue;
                if (visBegSide.count(nextCode)) return d + 1 + visBegSide[nextCode];
                visGoalSide[nextCode] = d + 1;
                q.push({nextCode, true});
            }
        }
    }
    return INF;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Read all lines
    vector<string> lines;
    string line;
    while (getline(cin, line)) {
        if (line == "faruk") break;
        if (!line.empty()) lines.push_back(line);
    }

    int n = lines.size();
    vector<int> results(n);

    // How many worker threads?
    unsigned hw = thread::hardware_concurrency();
    if (hw == 0) hw = 4;
    unsigned numThreads = 2;

    atomic<int> nextIdx{0};
    atomic<int> finished{0};
    mutex cout_mtx;

    vector<thread> workers;

    // Worker function
    auto worker = [&]() {
        while (true) {
            int idx = nextIdx.fetch_add(1);
            if (idx >= n) return;

            const string &ln = lines[idx];
            vector<int> goal = extractFinState(ln);
            vector<vector<int>> ops = getStateChanges(ln);

            int out = meetInMiddle(goal, ops);
            results[idx] = out;

            int done = ++finished;
            {
                lock_guard<mutex> lock(cout_mtx);
                cout << "done with line " << (idx+1)
                     << " out=" << out
                     << " (" << done << "/" << n << ")" << endl;
            }
        }
    };

    // Launch workers
    for (unsigned i = 0; i < numThreads; i++)
        workers.emplace_back(worker);

    // Join workers
    for (auto &t : workers) t.join();

    // Final sum
    int finOut = accumulate(results.begin(), results.end(), 0);
    cout << finOut << "\n";
}
