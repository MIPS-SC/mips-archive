// O(n log n). Hash + binary search for each radius, then a range maximum of
// prefix sums (sparse table).
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
const ull M = (1ULL << 61) - 1;
ull mul(ull a, ull b) {
    __uint128_t t = (__uint128_t)a * b;
    ull r = (ull)(t & M) + (ull)(t >> 61);
    return r >= M ? r - M : r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    cin >> s;
    long long w[26];
    for (auto &x : w) cin >> x;
    int n = s.size();
    ull B = chrono::steady_clock::now().time_since_epoch().count() % 1000000007ULL + 1000003;
    vector<ull> p(n + 1, 1), f(n + 1, 0), g(n + 1, 0);
    for (int i = 0; i < n; i++) {
        p[i + 1] = mul(p[i], B);
        f[i + 1] = (mul(f[i], B) + s[i]) % M;
        g[i + 1] = (mul(g[i], B) + s[n - 1 - i]) % M;
    }
    auto get = [&](const vector<ull> &h, int l, int r) {
        return (h[r] + M - mul(h[l], p[r - l])) % M;
    };
    vector<vector<long long>> t(1, vector<long long>(n + 1, 0));
    for (int i = 0; i < n; i++) t[0][i + 1] = t[0][i] + w[s[i] - 'a'];
    for (int j = 1; (1 << j) <= n + 1; j++) {
        t.emplace_back(n + 2 - (1 << j));
        for (int i = 0; i + (1 << j) <= n + 1; i++)
            t[j][i] = max(t[j - 1][i], t[j - 1][i + (1 << (j - 1))]);
    }
    auto rmq = [&](int l, int r) {
        int j = 31 - __builtin_clz(r - l + 1);
        return max(t[j][l], t[j][r - (1 << j) + 1]);
    };
    // largest k with s[a-k..a) mirrored by s[b..b+k)
    auto radius = [&](int a, int b) {
        int lo = 0, hi = min(a, n - b);
        while (lo < hi) {
            int k = (lo + hi + 1) / 2;
            if (get(f, b, b + k) == get(g, n - a, n - a + k)) lo = k;
            else hi = k - 1;
        }
        return lo;
    };
    long long best = LLONG_MIN;
    for (int i = 0; i < n; i++) {
        int k = radius(i, i + 1);
        best = max(best, w[s[i] - 'a'] + 2 * (rmq(i + 1, i + 1 + k) - t[0][i + 1]));
        k = radius(i, i);
        if (k) best = max(best, 2 * (rmq(i + 1, i + k) - t[0][i]));
    }
    cout << best << "\n";
}
