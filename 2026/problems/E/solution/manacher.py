import sys


def main():
    data = sys.stdin.read().split()
    s = data[0]
    w = list(map(int, data[1:27]))
    n = len(s)
    pre = [0] * (n + 1)
    for i, c in enumerate(s):
        pre[i + 1] = pre[i] + w[ord(c) - 97]
    best = -10**18
    for e in (0, 1):  # odd lengths, then even lengths
        d = [0] * n
        l, r = 0, -1
        for i in range(n):
            k = 0
            if i <= r:
                k = min(d[l + r - i + e], r - i + 1)
            a = i - k - e
            b = i + k
            while a >= 0 and b < n and s[a] == s[b]:
                v = pre[b + 1] - pre[a]
                if v > best:
                    best = v
                a -= 1
                b += 1
            d[i] = b - i
            if b - 1 > r:
                l, r = a + 1, b - 1
    print(best)


main()
