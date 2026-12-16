class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();
        if (n <= 2) return n;

        vector<int> pref(n, 1), suff(n, 1);

        // Longest non-decreasing subarray ending at i
        for (int i = 1; i < n; ++i) {
            if (nums[i] >= nums[i - 1]) {
                pref[i] = pref[i - 1] + 1;
            }
        }

        // Longest non-decreasing subarray starting at i
        for (int i = n - 2; i >= 0; --i) {
            if (nums[i] <= nums[i + 1]) {
                suff[i] = suff[i + 1] + 1;
            }
        }

        // Case 0: No replacement needed
        int ans = *max_element(pref.begin(), pref.end());

        // Case 1: Replace nums[i]
        for (int i = 0; i < n; ++i) {
            if (i > 0) {
                ans = max(ans, pref[i - 1] + 1);
            }
            if (i + 1 < n) {
                ans = max(ans, suff[i + 1] + 1);
            }
            if (i > 0 && i + 1 < n && nums[i - 1] <= nums[i + 1]) {
                ans = max(ans, pref[i - 1] + 1 + suff[i + 1]);
            }
        }

        return ans;
    }
};