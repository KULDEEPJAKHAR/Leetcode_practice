class Solution {
public:
    long long appealSum(string s) {
        long long total = 0;
        long long cur = 0;
        int last[26];
        fill(last, last + 26, -1);

        for (int i = 0; i < static_cast<int>(s.size()); ++i) {
            int c = s[i] - 'a';
            // Substrings ending at i that include s[i] as a distinct character
            // start anywhere in (last[c], i], so there are (i - last[c]) of them.
            cur += i - last[c];
            total += cur;
            last[c] = i;
        }

        return total;
    }
};