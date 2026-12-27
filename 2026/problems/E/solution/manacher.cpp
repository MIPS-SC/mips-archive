// O(n). Every distinct palindrome is seen at some successful expansion of
// Manacher's algorithm, so evaluating the sum there is enough.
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
    vector<long long> pre(n + 1, 0);
    for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + w[s[i] - 'a'];
    long long best = LLONG_MIN;

    vector<int> d(n);
    // odd: d[i] = number of palindromes centered at i
    for (int i = 0, l = 0, r = -1; i < n; i++) {
        int k = i > r ? 0 : min(d[l + r - i], r - i + 1);
        while (i - k >= 0 && i + k < n && s[i - k] == s[i + k]) {
            best = max(best, pre[i + k + 1] - pre[i - k]);
            k++;
        }
        d[i] = k;
        if (i + k - 1 > r) l = i - k + 1, r = i + k - 1;
    }
    // even: the center is between i-1 and i
    for (int i = 0, l = 0, r = -1; i < n; i++) {
        int k = i > r ? 0 : min(d[l + r - i + 1], r - i + 1);
        while (i - k - 1 >= 0 && i + k < n && s[i - k - 1] == s[i + k]) {
            best = max(best, pre[i + k + 1] - pre[i - k - 1]);
            k++;
        }
        d[i] = k;
        if (i + k - 1 > r) l = i - k, r = i + k - 1;
    }
    cout << best << "\n";
}
