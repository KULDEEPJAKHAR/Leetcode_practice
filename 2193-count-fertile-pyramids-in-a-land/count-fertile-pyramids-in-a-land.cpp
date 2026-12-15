class Solution {
private:
    int count(vector<vector<int>> dp) {
        int m = dp.size();
        int n = dp[0].size();
        int total = 0;

        // Traverse bottom-up from the second-to-last row
        for (int r = m - 2; r >= 0; --r) {
            for (int c = 1; c < n - 1; ++c) {
                if (dp[r][c] == 1 && dp[r + 1][c] >= 1) {
                    dp[r][c] = 1 + min(dp[r + 1][c - 1], dp[r + 1][c + 1]);
                    total += dp[r][c] - 1;
                }
            }
        }
        return total;
    }

public:
    int countPyramids(vector<vector<int>>& grid) {
        int ans = count(grid);
        
        // Flip the grid upside down to count inverse pyramids with the same logic
        reverse(grid.begin(), grid.end());
        ans += count(grid);
        
        return ans;
    }
};