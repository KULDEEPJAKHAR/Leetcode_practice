class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        // ASCII table for O(1) lookup: canReplace[from][to]
        bool canReplace[128][128] = {false};
        
        // A character can always match itself (0 replacements)
        for (int i = 0; i < 128; ++i) {
            canReplace[i][i] = true;
        }
        
        // Populate allowed 1-step transformations
        for (const auto& m : mappings) {
            canReplace[m[0]][m[1]] = true;
        }
        
        int n = s.length();
        int m = sub.length();
        
        // Try every possible starting position in s
        for (int i = 0; i <= n - m; ++i) {
            bool match = true;
            for (int j = 0; j < m; ++j) {
                if (!canReplace[sub[j]][s[i + j]]) {
                    match = false;
                    break;
                }
            }
            if (match) return true;
        }
        
        return false;
    }
};