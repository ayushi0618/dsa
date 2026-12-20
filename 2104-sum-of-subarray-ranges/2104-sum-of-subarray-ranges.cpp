#include <vector>
#include <stack>

class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        long long sumMax = 0;
        long long sumMin = 0;

        // Monotonic decreasing stack (stores indices) for subarray maximums
        stack<int> stMax;
        for (int i = 0; i <= n; ++i) {
            while (!stMax.empty() && (i == n || nums[stMax.top()] <= nums[i])) {
                int mid = stMax.top();
                stMax.pop();
                int left = stMax.empty() ? -1 : stMax.top();
                int right = i;
                long long count = static_cast<long long>(mid - left) * (right - mid);
                sumMax += static_cast<long long>(nums[mid]) * count;
            }
            stMax.push(i);
        }

        // Monotonic increasing stack (stores indices) for subarray minimums
        stack<int> stMin;
        for (int i = 0; i <= n; ++i) {
            while (!stMin.empty() && (i == n || nums[stMin.top()] >= nums[i])) {
                int mid = stMin.top();
                stMin.pop();
                int left = stMin.empty() ? -1 : stMin.top();
                int right = i;
                long long count = static_cast<long long>(mid - left) * (right - mid);
                sumMin += static_cast<long long>(nums[mid]) * count;
            }
            stMin.push(i);
        }

        return sumMax - sumMin;
    }
};