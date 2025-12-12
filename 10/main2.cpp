#include <bits/stdc++.h>
#define all(a) a.begin(), a.end()
#define mp make_pair

using namespace std;

typedef long long ll;
typedef pair<int, int> pii;

const int INF = 1e9;

vector<int> extractFinState(string x) {
    int l = find(all(x), '{') - x.begin(), r = find(all(x), '}') - x.begin();
    vector<int> out;
    vector<int> commas = {l};
    for (int i = l; i < r; i++)
        if (x[i] == ',')
            commas.push_back(i);
    commas.push_back(r);
    for (int i = 0; i < commas.size() - 1; i++)     
        out.push_back(stoi(x.substr(commas[i] + 1, commas[i] - commas[i + 1] - 1)));
    
    return out;
}

vector<vector<int> > getStateChanges(string x) {
    vector<int> startIdxs, endIdxs;
    for (int i = 0; i < x.size(); i++) {
        if (x[i] == '(')
            startIdxs.push_back(i);
        if (x[i] == ')')
            endIdxs.push_back(i);
    }

    vector<vector<int> > ops;
    for (int id = 0; id < startIdxs.size(); id++) {
        int l = startIdxs[id] + 1, r = endIdxs[id];
        vector<int> commas = {l - 1};
        for (int i = l; i < r; i++)
            if (x[i] == ',')
                commas.push_back(i);
        commas.push_back(r);
        vector<int> op;
        for (int i = 0; i < commas.size() - 1; i++)     
            op .push_back(stoi(x.substr(commas[i] + 1, commas[i] - commas[i + 1] - 1)));
        ops.push_back(op);
    }
    return ops;
}

int recur(int id, vector<pii> &order, int cOp, vector<int> &goalState, int numOps, vector<int> &currState, vector<vector<int> > &ops) {
    if (cOp == ops.size())
    {
        int cSwitch = order[id].second;
        if (goalState[cSwitch] != currState[cSwitch])
            return INF;
        id++, cOp = 0;
    }

    if (id == goalState.size())
        return numOps;
    int cSwitch = order[id].second;
    if (goalState[cSwitch] == currState[cSwitch])
        return recur(id + 1, order, 0, goalState, numOps, currState, ops);

    int leftForMe = goalState[cSwitch] - currState[cSwitch];
    int out = INF;
    if (!count(all(ops[cOp]), cSwitch))
        return recur(id, order, cOp + 1, goalState, numOps, currState, ops);
    for (int howMany = 0; howMany <= leftForMe; howMany++) {
        vector<int> newState = currState;
        bool ok = true;
        for (int i : ops[cOp])
        {
            currState[i] += howMany;
            if (currState[i] > goalState[i])
                ok = false;
        }
        if (ok)
            out = min(out, recur(id, order, cOp + 1, goalState, numOps + howMany, currState, ops));
        for (int i : ops[cOp])
            currState[i] -= howMany;
    }

    return out;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);

    string line;
    int finOut = 0; int lin = 0;
    while (getline(cin, line)) {
        if (line == "faruk")
            break;
        vector<int> goalState = extractFinState(line);
        vector<vector<int> > ops = getStateChanges(line);

        vector<pii> order;
        for (int i = 0; i < goalState.size(); i++)
        {
            int numAppear = 0;
            for (int j = 0; j < ops.size(); j++)
                numAppear += count(all(ops[j]), numAppear);
            order.emplace_back(numAppear, i);
        }
        sort(all(order));
        
        vector<int> currState(goalState.size());
        int out = recur(0, order, 0, goalState, 0, currState, ops);

        cout << "done with line " << ++lin << endl;
        finOut += out;
    }

    cout << finOut << "\n";
}
