#include <bits/stdc++.h>
#define all(a) a.begin(), a.end()
#define mp make_pair

using namespace std;

typedef long long ll;
typedef pair<ll, ll> pii;

pair<string, string> seperateStrings(string x) {
    int comma = find(all(x), '-') - x.begin();
    string s1(x.begin(), x.begin() + comma);
    string s2(x.begin() + comma + 1, x.end());
    return mp(s1, s2);
}

ll myStrToLL(string x) {
    ll out = 0;
    for (int i = 0; i < x.size(); i++)
        out *= 10, out += x[i] - '0';
    return out;
}

bool cmp(pii a, pii b) {
    if (a.first == b.first)
        return a.second > b.second;
    return a.first < b.first;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);

    vector<pii> ranges;
    string s;
    while (getline(cin, s)) {
        if (s.empty())
            break;
        pair<string, string> strs = seperateStrings(s);
        ranges.emplace_back(myStrToLL(strs.first), myStrToLL(strs.second));
    }

    
    sort(all(ranges), cmp);
    vector<pii> imp = {ranges[0]};
    for (int i = 1; i < ranges.size(); i++)
        if (ranges[i].second > imp.back().second)
            imp.push_back(ranges[i]);
    

    int out = 0;
    while (getline(cin, s)) {
        if (s.empty())
            break;
        ll val = myStrToLL(s);
        auto it = upper_bound(all(imp), mp(val, (ll)-1));
        if (it == imp.begin())
            continue;
        it--;
        if (it->first <= val and it->second >= val)
            out++;
    }
    cout << out << "\n";
}
