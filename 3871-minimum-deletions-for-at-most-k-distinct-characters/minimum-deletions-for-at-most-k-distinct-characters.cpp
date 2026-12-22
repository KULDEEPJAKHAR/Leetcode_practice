#include <algorithm>
#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    int minDeletion(string s, int k) {
        // Count frequency of each lowercase English letter
        vector<int> freq(26, 0);
        for (char c : s) {
            freq[c - 'a']++;
        }

        // Sort frequencies in descending order
        sort(freq.begin(), freq.end(), greater<int>());

        // Sum all frequencies beyond the top k
        int deletions = 0;
        for (int i = k; i < 26; i++) {
            deletions += freq[i];
        }

        return deletions;
    }
};