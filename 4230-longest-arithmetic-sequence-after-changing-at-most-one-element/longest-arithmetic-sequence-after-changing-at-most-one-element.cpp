class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        if (n <= 2) return n;

        // L[i] = longest arithmetic subarray ending at i
        vector<int> L(n, 2);
        L[0] = 1;
        for (int i = 2; i < n; ++i) {
            if (nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2]) {
                L[i] = L[i - 1] + 1;
            }
        }

        // R[i] = longest arithmetic subarray starting at i
        vector<int> R(n, 2);
        R[n - 1] = 1;
        for (int i = n - 3; i >= 0; --i) {
            if (nums[i + 1] - nums[i] == nums[i + 2] - nums[i + 1]) {
                R[i] = R[i + 1] + 1;
            }
        }

        int ans = 0;
        for (int len : L) {
            ans = max(ans, len);
        }

        for (int i = 0; i < n; ++i) {
            // Case 1: Extend the arithmetic subarray from the left
            if (i > 0) {
                ans = max(ans, L[i - 1] + 1);
            }
            // Case 2: Extend the arithmetic subarray from the right
            if (i < n - 1) {
                ans = max(ans, R[i + 1] + 1);
            }
            // Case 3: Bridge the left and right subarrays by replacing nums[i]
            if (i > 0 && i < n - 1 && (nums[i + 1] - nums[i - 1]) % 2 == 0) {
                int d = (nums[i + 1] - nums[i - 1]) / 2;
                int leftLen = 1;
                int rightLen = 1;

                if (i >= 2 && nums[i - 1] - nums[i - 2] == d) {
                    leftLen = L[i - 1];
                }
                if (i <= n - 3 && nums[i + 2] - nums[i + 1] == d) {
                    rightLen = R[i + 1];
                }

                ans = max(ans, leftLen + 1 + rightLen);
            }
        }

        return ans;
    }
};