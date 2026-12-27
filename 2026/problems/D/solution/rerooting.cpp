// O(n) without the diameter: need[x] = max over crystals of dist - reach,
// first inside the subtree of x, then through its parent (top two children).
#include <bits/stdc++.h>
using namespace std;

const long long NONE = -4e18;

int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    vector<vector<pair<int, int>>> e(n + 1);
    for (int i = 1; i < n; i++) {
        int a, b, w;
        scanf("%d %d %d", &a, &b, &w);
        e[a].push_back({b, w});
        e[b].push_back({a, w});
    }
    vector<long long> own(n + 1, NONE), down(n + 1, NONE), up(n + 1, NONE);
    while (k--) {
        int g;
        long long r;
        scanf("%d %lld", &g, &r);
        own[g] = -r;
    }
    vector<int> q = {1}, par(n + 1, 0);
    for (int i = 0; i < (int)q.size(); i++)
        for (auto [y, w] : e[q[i]]) if (y != par[q[i]]) par[y] = q[i], q.push_back(y);
    for (int i = n - 1; i >= 0; i--) {
        int x = q[i];
        down[x] = own[x];
        for (auto [y, w] : e[x]) if (y != par[x]) down[x] = max(down[x], down[y] + w);
    }
    int answer = 0;
    for (int x : q) {
        long long b1 = max(own[x], up[x]), b2 = NONE;
        int from = 0;
        for (auto [y, w] : e[x]) if (y != par[x]) {
            long long t = down[y] + w;
            if (t > b1) b2 = b1, b1 = t, from = y;
            else b2 = max(b2, t);
        }
        for (auto [y, w] : e[x]) if (y != par[x]) up[y] = (from == y ? b2 : b1) + w;
        answer += b1 <= 0;
    }
    printf("%d\n", answer);
}
