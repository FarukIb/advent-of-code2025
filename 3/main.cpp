#include <bits/stdc++.h>
#define all(a) a.begin(), a.end()
#define mp make_pair

using namespace std;

typedef long long ll;
typedef pair<int, int> pii;

int pToInt(char x, char y) {return (x - '0') * 10 + y - '0';}

const int NDIGS = 12;

ll doString(string x) {
    vector<ll> largest(NDIGS + 1);
    for (int i = 0; i < x.size(); i++) {
        ll myDig = x[i] - '0';
        for (int j = NDIGS; j > 1; j--)
            largest[j] = max(largest[j], largest[j - 1] * 10 + myDig);
        largest[1] = max(largest[1], myDig);
    }
    return largest[NDIGS];
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);

    ll out = 0;
    string str;
    while (cin >> str) {
        if (str == "faruk")
            break;
        out += doString(str);
    }
    cout << out << "\n";
}