class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        // need[v] holds a bitmask of all prerequisites (u -> v) required before v
        vector<int> need(n, 0);
        for (const auto& e : edges) {
            need[e[1]] |= (1 << e[0]);
        }

        int fullMask = 1 << n;
        vector<int> dp(fullMask, -1);
        dp[0] = 0;

        for (int mask = 0; mask < fullMask; ++mask) {
            if (dp[mask] == -1) continue; // Skip unreachable states

            int pos = __builtin_popcount(mask) + 1;

            for (int i = 0; i < n; ++i) {
                // Skip if node i is already placed
                if (mask & (1 << i)) continue;

                // Check if all prerequisites of node i are already placed
                if ((mask & need[i]) == need[i]) {
                    int nextMask = mask | (1 << i);
                    dp[nextMask] = max(dp[nextMask], dp[mask] + score[i] * pos);
                }
            }
        }

        return dp[fullMask - 1];
    }
};