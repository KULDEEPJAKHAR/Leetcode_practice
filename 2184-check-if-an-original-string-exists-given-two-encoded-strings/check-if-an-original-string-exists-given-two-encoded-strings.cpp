#include <string>
#include <unordered_set>
#include <cctype>

using namespace std;

class Solution {
public:
    bool possiblyEquals(string s1, string s2) {
        int n = s1.size(), m = s2.size();
        // Offset diff by 1000 so it stays non-negative for bit-packing.
        unordered_set<long long> visited;

        auto dfs = [&](auto& self, int i, int j, int diff) -> bool {
            if (i == n && j == m) return diff == 0;

            long long key = (static_cast<long long>(i) << 24) |
                            (static_cast<long long>(j) << 14) |
                            static_cast<long long>(diff + 1000);
            if (visited.count(key)) return false;
            visited.insert(key);

            // 1. Expand a digit run in s1 (adds to diff).
            if (i < n && isdigit(static_cast<unsigned char>(s1[i]))) {
                int val = 0;
                for (int k = i; k < n && k < i + 3 && isdigit(static_cast<unsigned char>(s1[k])); ++k) {
                    val = val * 10 + (s1[k] - '0');
                    if (self(self, k + 1, j, diff + val)) return true;
                }
                return false;
            }

            // 2. Expand a digit run in s2 (subtracts from diff).
            if (j < m && isdigit(static_cast<unsigned char>(s2[j]))) {
                int val = 0;
                for (int k = j; k < m && k < j + 3 && isdigit(static_cast<unsigned char>(s2[k])); ++k) {
                    val = val * 10 + (s2[k] - '0');
                    if (self(self, i, k + 1, diff - val)) return true;
                }
                return false;
            }

            // 3. Match letters against pending wildcard debt or directly.
            if (diff > 0) {
                return j < m && self(self, i, j + 1, diff - 1);
            }
            if (diff < 0) {
                return i < n && self(self, i + 1, j, diff + 1);
            }
            return i < n && j < m && s1[i] == s2[j] && self(self, i + 1, j + 1, 0);
        };

        return dfs(dfs, 0, 0, 0);
    }
};