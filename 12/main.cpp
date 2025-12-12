#include <bits/stdc++.h>
#define all(a) a.begin(), a.end()
#define mp make_pair

using namespace std;

typedef long long ll;
typedef pair<int, int> pii;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);

    int numShapes = 6;
    int h = 3, w = 3;
    vector<vector<string> > shapes;
    vector<pii> dims;
    vector<vector<int> > reqs;

    int n1; char c;
    while (cin >> n1 >> c) {
        if (c == ':') {
            vector<string> inp(3);
            for (int i = 0; i < h; i++)
                cin >> inp[i];
            shapes.push_back(inp);
        } else if (c == 'x') {
            int n2;
            cin >> n2;
            cin >> c;

            dims.emplace_back(n1, n2);
            vector<int> currReq(numShapes);
            for (int i = 0; i < numShapes; i++)
                cin >> currReq[i];
            reqs.push_back(currReq);
        } else if (n1 == -1 || c == 'f')
            break;
    }

    int numCantFs = 0, numFree = 0;
    for (int i = 0; i < dims.size(); i++) {
        int totArea = dims[i].first * dims[i].second;
        int numSpots = (dims[i].first / 3) * (dims[i].second / 3);
        if (numSpots >= accumulate(all(reqs[i]), 0LL))
        {
            cout << i << " is free\n";
            numFree++;
        } else {
            int numNeeded = 0;
            numNeeded += reqs[i][0] * 7;
            numNeeded += reqs[i][1] * 7;
            numNeeded += reqs[i][2] * 6;
            numNeeded += reqs[i][3] * 7;
            numNeeded += reqs[i][4] * 7;
            numNeeded += reqs[i][5] * 5;
            if (numNeeded > totArea) {
                cout << i << " fs cant\n";
                numCantFs++;
            }
        }
    }

    cout << numCantFs << " " << numFree << "\n";
}