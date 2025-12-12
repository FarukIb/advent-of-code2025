#include <bits/stdc++.h>
#define all(a) a.begin(), a.end()
#define mp make_pair

using namespace std;

typedef long long ll;
typedef pair<int, int> pii;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);

    vector<ll> nums;
    vector<string> ops;
    string s;
    while (cin >> s) {
        if (s == "faruk")
            break;
        if (s == "*" || s == "+")
            ops.push_back(s);
        else
            nums.push_back(stoll(s));
    }

    ll out = 0;
    for (int i = 0; i < ops.size(); i++) {
        ll val = 0;
        if (ops[i] == "*")
            val = 1;
        for (int j = i; j < nums.size(); j += ops.size()) {
            if (ops[i] == "*")
                val *= nums[j];
            else
                val += nums[j];
        }
        out += val;
    }
    cout << out << "\n";
}
