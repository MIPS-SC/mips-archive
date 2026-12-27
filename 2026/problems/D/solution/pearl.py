import sys


def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    n, k = data[0], data[1]
    e = [[] for _ in range(n + 1)]
    t = 2 + 3 * (n - 1)
    for a, b, w in zip(data[2:t:3], data[3:t:3], data[4:t:3]):
        e[a].append((b, w))
        e[b].append((a, w))
    crystals = list(zip(data[t::2], data[t + 1::2]))

    def dist(s):
        d = [-1] * (n + 1)
        d[s] = 0
        q = [s]
        for x in q:
            dx = d[x]
            for y, w in e[x]:
                if d[y] < 0:
                    d[y] = dx + w
                    q.append(y)
        return d

    d = dist(1)
    a, ra = max(crystals, key=lambda c: d[c[0]] - c[1])
    da = dist(a)
    b, rb = max(crystals, key=lambda c: da[c[0]] - c[1])
    db = dist(b)
    print(sum(da[x] <= ra and db[x] <= rb for x in range(1, n + 1)))


main()
