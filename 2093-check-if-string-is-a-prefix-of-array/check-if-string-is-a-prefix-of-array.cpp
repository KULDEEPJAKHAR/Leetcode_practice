class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        int i = 0;
        int n = s.size();

        for (const string& word : words) {
            for (char ch : word) {
                if (i < n && ch == s[i]) {
                    ++i;
                } else {
                    // Either s ended mid-word or a character mismatched
                    return false;
                }
            }
            if (i == n) {
                // Matched s exactly at the end of a word
                return true;
            }
        }

        // Ran out of words before matching all of s
        return false;
    }
};