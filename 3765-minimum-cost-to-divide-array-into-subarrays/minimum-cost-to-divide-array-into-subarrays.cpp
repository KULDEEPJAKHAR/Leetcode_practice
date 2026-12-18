class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();
        vector<long long> prefN(n + 1, 0), prefC(n + 1, 0);
        
        for (int i = 0; i < n; ++i) {
            prefN[i + 1] = prefN[i] + nums[i];
            prefC[i + 1] = prefC[i] + cost[i];
        }
        
        // dp[l] = min cost to divide suffix nums[l..n-1]
        vector<long long> dp(n + 1, 0);
        
        for (int l = n - 1; l >= 0; --l) {
            long long best = LLONG_MAX;
            long long kContribution = 1LL * k * (prefC[n] - prefC[l]);
            
            for (int r = l; r < n; ++r) {
                long long subCost = prefN[r + 1] * (prefC[r + 1] - prefC[l]);
                best = min(best, subCost + kContribution + dp[r + 1]);
            }
            dp[l] = best;
        }
        
        return dp[0];
    }
};