// O(26 n) memory, O(n) time. Palindromic tree: each node is a distinct palindrome.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    cin >> s;
    long long w[26];
    for (auto &x : w) cin >> x;
    int n = s.size();
    vector<array<int, 26>> to(n + 2);
    vector<int> len(n + 2), link(n + 2);
    vector<long long> val(n + 2);
    len[0] = -1; link[0] = 0;   // imaginary root
    len[1] = 0;  link[1] = 0;   // empty palindrome
    int cnt = 2, last = 1;
    long long best = LLONG_MIN;
    auto up = [&](int v, int i) {
        while (i - len[v] - 1 < 0 || s[i - len[v] - 1] != s[i]) v = link[v];
        return v;
    };
    for (int i = 0; i < n; i++) {
        int c = s[i] - 'a';
        int p = up(last, i);
        if (!to[p][c]) {
            int v = cnt++;
            len[v] = len[p] + 2;
            link[v] = len[v] == 1 ? 1 : to[up(link[p], i)][c];
            val[v] = len[v] == 1 ? w[c] : val[p] + 2 * w[c];
            best = max(best, val[v]);
            to[p][c] = v;
        }
        last = to[p][c];
    }
    cout << best << "\n";
}
