class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        long long sumMax = 0;
        long long sumMin = 0;

        vector<int> st;

        // 1. Sum of subarray minimums
        // Left boundary: strictly greater (>) popped; Right boundary: greater or equal (>=)
        for (int i = 0; i <= n; ++i) {
            while (!st.empty() && (i == n || nums[st.back()] >= nums[i])) {
                int mid = st.back();
                st.pop_back();
                int left = st.empty() ? -1 : st.back();
                int right = i;
                long long count = static_cast<long long>(mid - left) * (right - mid);
                sumMin += static_cast<long long>(nums[mid]) * count;
            }
            st.push_back(i);
        }

        st.clear();

        // 2. Sum of subarray maximums
        // Left boundary: strictly smaller (<) popped; Right boundary: smaller or equal (<=)
        for (int i = 0; i <= n; ++i) {
            while (!st.empty() && (i == n || nums[st.back()] <= nums[i])) {
                int mid = st.back();
                st.pop_back();
                int left = st.empty() ? -1 : st.back();
                int right = i;
                long long count = static_cast<long long>(mid - left) * (right - mid);
                sumMax += static_cast<long long>(nums[mid]) * count;
            }
            st.push_back(i);
        }

        return sumMax - sumMin;
    }
};