#include <bits/stdc++.h>
#include <thread>
#include <mutex>
#include <atomic>
#include <numeric>

#define all(a) a.begin(), a.end()
using namespace std;

typedef long long ll;
typedef pair<int,int> pii;

const int INF = 1e9;

// ---------------- Parsing ----------------

vector<int> extractFinState(const string &x) {
    int l = find(all(x), '{') - x.begin();
    int r = find(all(x), '}') - x.begin();
    vector<int> out;
    vector<int> commas = {l};
    for (int i = l; i < r; i++)
        if (x[i] == ',')
            commas.push_back(i);
    commas.push_back(r);
    for (int i = 0; i < (int)commas.size() - 1; i++) {
        int start = commas[i] + 1;
        int len   = commas[i + 1] - commas[i] - 1; // fixed length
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
        vector<int> commas = {l - 1};
        for (int i = l; i < r; i++)
            if (x[i] == ',')
                commas.push_back(i);
        commas.push_back(r);
        vector<int> op;
        for (int i = 0; i < (int)commas.size() - 1; i++) {
            int start = commas[i] + 1;
            int len   = commas[i + 1] - commas[i] - 1; // fixed length
            op.push_back(stoi(x.substr(start, len)));
        }
        ops.push_back(op);
    }
    return ops;
}

// ---------------- Recursive solver ----------------

int recur(int id,
          vector<pii> &order,
          int cOp,
          vector<int> &goalState,
          int numOps,
          vector<int> &currState,
          vector<vector<int>> &ops,
          int &bestOps)
{
    if (numOps >= bestOps)
        return INF;
    if (cOp == (int)ops.size()) {
        int cSwitch = order[id].second;
        if (goalState[cSwitch] != currState[cSwitch])
            return INF;
        id++;
        cOp = 0;
    }

    if (id == (int)goalState.size())
    {
        bestOps = min(bestOps, numOps);
        return numOps;
    }

    int cSwitch = order[id].second;
    if (goalState[cSwitch] == currState[cSwitch])
        return recur(id + 1, order, 0, goalState, numOps, currState, ops, bestOps);

    int leftForMe = goalState[cSwitch] - currState[cSwitch];
    int out = INF;

    while (cOp < ops.size() and !count(all(ops[cOp]), cSwitch))
        cOp++;
    if (cOp == ops.size()) {
        if (currState[cSwitch] == goalState[cSwitch])
            return recur(id, order, cOp, goalState, numOps, currState, ops, bestOps);
        else
            return INF;
    }

    for (int howMany = 0; howMany <= leftForMe; howMany++) {
        bool ok = true;
        for (int i : ops[cOp]) {
            currState[i] += howMany;
            if (currState[i] > goalState[i])
                ok = false;
        }
        if (ok)
            out = min(out,
                      recur(id, order, cOp + 1, goalState,
                            numOps + howMany, currState, ops, bestOps));
        for (int i : ops[cOp])
            currState[i] -= howMany;
    }

    return out;
}

void partitionsRecur(int me, int myGoal, int cOp, vector<int> part, vector<vector<int> > &parts, const vector<vector<int> >&ops) {
    if (myGoal == 0)
    {
        parts.push_back(part);
        return;
    }
    if (cOp == ops.size())
        return;
    if (!count(all(ops[cOp]), me))
    {
        partitionsRecur(me, myGoal, cOp + 1, part, parts, ops);
        return;
    }
    for (int j = 0; j <= myGoal; j++) {
        part[cOp] = j;
        partitionsRecur(me, myGoal - j, cOp + 1, part, parts, ops);
    }
}

vector<vector<int> > getPartitions(int me, int myGoal, const vector<vector<int> >&ops) {
    vector<vector<int> > out;
    vector<int> part(ops.size());
    partitionsRecur(me, myGoal, 0, part, out, ops);
    return out;
}

// ---------------- Multithreaded main ----------------

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Read all lines
    vector<string> lines;
    string line;
    while (getline(cin, line)) {
        if (line == "faruk")
            break;
        if (!line.empty())
            lines.push_back(line);
    }

    int n = (int)lines.size();
    if (n == 0) {
        cout << 0 << "\n";
        return 0;
    }

    vector<int> results(n);

    // Decide number of worker threads
    unsigned hw = thread::hardware_concurrency();
    if (hw == 0) hw = 4;
    unsigned numThreads = min<unsigned>(hw, n);

    atomic<int> nextIdx{0};
    atomic<int> finished{0};
    mutex cout_mtx;

    vector<thread> workers;

    auto worker = [&]() {
        while (true) {
            int idx = nextIdx.fetch_add(1);
            if (idx >= n) return;

            const string &ln = lines[idx];

            vector<int> goalState = extractFinState(ln);
            vector<vector<int>> ops = getStateChanges(ln);

            vector<pii> order;
            for (int i = 0; i < (int)goalState.size(); i++) {
                int numAppear = 0;
                for (int j = 0; j < (int)ops.size(); j++)
                    numAppear += count(all(ops[j]), i); // use i, not numAppear
                order.emplace_back(numAppear, i);
            }
            sort(all(order), greater<pii>()); // less constrained first

            vector<vector<int> > partitions = getPartitions(order[0].second, goalState[order[0].second], ops);

            vector<int> currState(goalState.size());
            int ans = INF;
            int out = recur(0, order, 0, goalState, 0, currState, ops, ans);
            results[idx] = out;

            int done = ++finished;
            {
                lock_guard<mutex> lock(cout_mtx);
                cout << "done with line " << (idx + 1)
                     << " out=" << out
                     << " (" << done << "/" << n << ")" << endl;
            }
        }
    };

    // Launch workers
    for (unsigned i = 0; i < numThreads; i++)
        workers.emplace_back(worker);

    // Join workers
    for (auto &t : workers)
        t.join();

    int finOut = accumulate(results.begin(), results.end(), 0);
    cout << finOut << "\n";

    return 0;
}
