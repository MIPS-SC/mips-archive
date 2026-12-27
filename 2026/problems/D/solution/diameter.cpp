// O(n). Crystal i allows motif x when dist(x, g_i) - r_i <= 0. Give crystal i a tail
// of length R - r_i (R = largest reach). The crystal that is hardest to satisfy from x is the
// farthest tail end, and in a tree that is always an end of the diameter of the tail ends.
// So only two crystals matter.
#include <bits/stdc++.h>
using namespace std;

int n, k;
vector<vector<pair<int, int>>> e;

vector<long long> dist(int s) {
    vector<long long> d(n + 1, -1);
    vector<int> q = {s};
    d[s] = 0;
    for (size_t i = 0; i < q.size(); i++)
        for (auto [y, w] : e[q[i]]) if (d[y] < 0) d[y] = d[q[i]] + w, q.push_back(y);
    return d;
}

int main() {
    scanf("%d %d", &n, &k);
    e.resize(n + 1);
    for (int i = 1; i < n; i++) {
        int a, b, w;
        scanf("%d %d %d", &a, &b, &w);
        e[a].push_back({b, w});
        e[b].push_back({a, w});
    }
    vector<int> g(k);
    vector<long long> r(k);
    for (int i = 0; i < k; i++) scanf("%d %lld", &g[i], &r[i]);
    auto hardest = [&](const vector<long long> &d) {
        int b = 0;
        for (int i = 1; i < k; i++) if (d[g[i]] - r[i] > d[g[b]] - r[b]) b = i;
        return b;
    };
    int a = hardest(dist(1));
    auto da = dist(g[a]);
    int b = hardest(da);
    auto db = dist(g[b]);
    int answer = 0;
    for (int x = 1; x <= n; x++) answer += da[x] <= r[a] && db[x] <= r[b];
    printf("%d\n", answer);
}
