#include <bits/stdc++.h>
#define all(a) a.begin(), a.end()
#define mp make_pair

using namespace std;

typedef long long ll;
typedef pair<int, int> pii;

bool isInvalid(string x) {
    if (x.size() % 2)
        return false;
    for (int i = 0; i < x.size() / 2; i++)
        if (x[i] != x[x.size() / 2 + i])
            return false;
    return true;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);

    string x;
    int val = 50;
    int out = 0; int cnt = 0;
    while (cin >> x) {
        cnt++;
        int sign = 1;
        if (x[0] == 'L')
            sign = -1;
        int t = 0;
        x.erase(x.begin());
        for (int i = 0; i < x.size(); i++)
            t *= 10, t += x[i] - '0';

        for (int i = 0; i < t; i++) {
            val += sign;
            val = (val % 100 + 100) % 100;
            if (val == 0)
                out++;
        }
    }
    cout << out << "\n";
}