import java.io.*;
import java.util.*;

public class Pearl {
    static int n, k;
    static int[] head, next, to, len;

    public static void main(String[] args) throws IOException {
        StreamTokenizer in = new StreamTokenizer(new BufferedReader(new InputStreamReader(System.in)));
        n = (int) read(in);
        k = (int) read(in);
        head = new int[n + 1];
        next = new int[2 * n + 2];
        to = new int[2 * n + 2];
        len = new int[2 * n + 2];
        int c = 1;
        for (int i = 1; i < n; i++) {
            int a = (int) read(in), b = (int) read(in), w = (int) read(in);
            to[c] = b; len[c] = w; next[c] = head[a]; head[a] = c++;
            to[c] = a; len[c] = w; next[c] = head[b]; head[b] = c++;
        }
        int[] g = new int[k];
        long[] r = new long[k];
        for (int i = 0; i < k; i++) { g[i] = (int) read(in); r[i] = read(in); }
        int a = hardest(dist(1), g, r);
        long[] da = dist(g[a]);
        int b = hardest(da, g, r);
        long[] db = dist(g[b]);
        int answer = 0;
        for (int x = 1; x <= n; x++) if (da[x] <= r[a] && db[x] <= r[b]) answer++;
        System.out.println(answer);
    }

    static int hardest(long[] d, int[] g, long[] r) {
        int b = 0;
        for (int i = 1; i < k; i++) if (d[g[i]] - r[i] > d[g[b]] - r[b]) b = i;
        return b;
    }

    static long[] dist(int s) {
        long[] d = new long[n + 1];
        Arrays.fill(d, -1);
        int[] q = new int[n];
        int size = 1;
        q[0] = s;
        d[s] = 0;
        for (int i = 0; i < size; i++)
            for (int j = head[q[i]]; j != 0; j = next[j])
                if (d[to[j]] < 0) { d[to[j]] = d[q[i]] + len[j]; q[size++] = to[j]; }
        return d;
    }

    static long read(StreamTokenizer in) throws IOException { in.nextToken(); return (long) in.nval; }
}
