class Solution {
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        int m = land.size();
        int n = land[0].size();
        vector<vector<int>> ans;

        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                // Skip forested land (0) or cells that belong to an already-started rectangle
                if (land[i][j] == 0 || 
                    (i > 0 && land[i - 1][j] == 1) || 
                    (j > 0 && land[i][j - 1] == 1)) {
                    continue;
                }

                // (i, j) is guaranteed to be the top-left corner of a rectangle
                int r2 = i;
                int c2 = j;

                while (r2 + 1 < m && land[r2 + 1][j] == 1) {
                    ++r2;
                }
                while (c2 + 1 < n && land[i][c2 + 1] == 1) {
                    ++c2;
                }

                ans.push_back({i, j, r2, c2});
            }
        }

        return ans;
    }
};