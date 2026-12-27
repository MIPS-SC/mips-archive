import java.io.*;
import java.util.*;

public class Manacher {
    public static void main(String[] args) throws IOException {
        BufferedReader in = new BufferedReader(new InputStreamReader(System.in));
        char[] s = in.readLine().trim().toCharArray();
        StringTokenizer st = new StringTokenizer(in.readLine());
        long[] w = new long[26];
        for (int i = 0; i < 26; i++) w[i] = Long.parseLong(st.nextToken());
        int n = s.length;
        long[] pre = new long[n + 1];
        for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + w[s[i] - 'a'];
        long best = Long.MIN_VALUE;
        // e = 0: odd lengths, e = 1: even lengths
        for (int e = 0; e < 2; e++) {
            int[] d = new int[n];
            int l = 0, r = -1;
            for (int i = 0; i < n; i++) {
                int k = i > r ? 0 : Math.min(d[l + r - i + e], r - i + 1);
                while (i - k - e >= 0 && i + k < n && s[i - k - e] == s[i + k]) {
                    best = Math.max(best, pre[i + k + 1] - pre[i - k - e]);
                    k++;
                }
                d[i] = k;
                if (i + k - 1 > r) {
                    l = i - k + 1 - e;
                    r = i + k - 1;
                }
            }
        }
        System.out.println(best);
    }
}
