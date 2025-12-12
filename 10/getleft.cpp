#include <bits/stdc++.h>
#define all(a) a.begin(), a.end()
#define mp make_pair

using namespace std;

typedef long long ll;
typedef pair<int, int> pii;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);

    string s; int num;
    set<int> nums;
    for (int i = 1; i <= 153; i++)
        nums.insert(i);
    while (cin >> s >> s >> s >> num >> s >> s) {
        if (s == "faruk")
            break;
        nums.erase(num);
    }
    for (int i : nums)
        cout << i << "\n";
}