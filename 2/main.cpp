#include <bits/stdc++.h>
#define all(a) a.begin(), a.end()
#define mp make_pair

using namespace std;

typedef long long ll;
typedef pair<int, int> pii;

bool isInvalid(string x, int rep) {
    if (rep == x.size())
        return false;
    for (int i = 0; i < rep; i++)
        for (int j = 0; j < x.size(); j += rep)
            if (x[i] != x[j + i])
                return false;
    return true;
}

bool isInvalid(string x) {
    for (int i = 1; i * i <= x.size(); i++)
    {
        if (x.size() % i != 0)
            continue;
        if (isInvalid(x, i) || isInvalid(x, x.size() / i))
            return true;
    }
    return false;
}

pair<string, string> seperateStrings(string x) {
    int comma = find(all(x), '-') - x.begin();
    string s1(x.begin(), x.begin() + comma);
    string s2(x.begin() + comma + 1, x.end());
    return mp(s1, s2);
}

vector<string> seperateCommas(string x) {
    string c;
    vector<string> out;
    for (int i = 0; i < x.size(); i++) {
        if (x[i] == ',')
            out.push_back(c), c = "";
        else
            c += x[i];
    }
    if (!c.empty())
        out.push_back(c);
    return out;
}

ll myStrToLL(string x) {
    ll out = 0;
    for (int i = 0; i < x.size(); i++)
        out *= 10, out += x[i] - '0';
    return out;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);

    string tot;
    cin >> tot;
    vector<string> alls = seperateCommas(tot);
    ll out = 0;
    for (string x : alls) {
        pair<string, string> t = seperateStrings(x);
        ll f = myStrToLL(t.first), s = myStrToLL(t.second);
        for (; f <= s; f++)
            if (isInvalid(to_string(f)))
                out += f;
    }

    cout << out << "\n";
}

//11-22,95-115,998-1012,1188511880-1188511890,222220-222224,1698522-1698528,446443-446449,38593856-38593862,565653-565659,824824821-824824827,2121212118-2121212124