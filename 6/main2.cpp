#include <bits/stdc++.h>
#define all(a) a.begin(), a.end()
#define mp make_pair

using namespace std;

typedef long long ll;
typedef pair<int, int> pii;

const int NUM_DIG = 9;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);

    vector<ll> nums;
    vector<string> inp;
    string s;
    while (getline(cin, s)) {
        if (s == "faruk")
            break;
        inp.push_back(s);
    }

    ll out = 0;
    for (int i = 0; i < inp[0].size(); i++) {
        // finding out where I end
        int endd = inp[0].size();
        for (int j = i + 1; j < endd; j++)
        {
            if (inp.back()[j] != ' ')
            {
                endd = j - 1;
                break;
            }
        }
        vector<ll> neww(NUM_DIG);
        for (int j = i; j < endd; j++) {
            int dig = j - i;
            for (int k = 0; k < inp.size() - 1; k++)
                if (inp[k][j] != ' ')
                    neww[dig] *= 10, neww[dig] += inp[k][j] - '0';
        }
        ll val = 0;
        char sign = inp.back()[i];
        if (sign == '*')
            val = 1;
        for (int j = 0; j < NUM_DIG; j++)
        {
            if (sign == '*' and neww[j] != 0)
                val *= neww[j];
            else
                val += neww[j];
        }

        out += val;
        i = endd;
    }
    cout << out << "\n";
}
