#include <algorithm>
#include <vector>

using namespace std;

class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        if (n <= 2) return n;

        vector<int> leftLen(n, 1);
        vector<long long> leftDiff(n, 0);
        for (int i = 1; i < n; ++i) {
            long long d = static_cast<long long>(nums[i]) - nums[i - 1];
            leftDiff[i] = d;
            if (i >= 2 && leftDiff[i - 1] == d) {
                leftLen[i] = leftLen[i - 1] + 1;
            } else {
                leftLen[i] = 2;
            }
        }

        vector<int> rightLen(n, 1);
        vector<long long> rightDiff(n, 0);
        for (int i = n - 2; i >= 0; --i) {
            long long d = static_cast<long long>(nums[i + 1]) - nums[i];
            rightDiff[i] = d;
            if (i + 2 < n && rightDiff[i + 1] == d) {
                rightLen[i] = rightLen[i + 1] + 1;
            } else {
                rightLen[i] = 2;
            }
        }

        int ans = 1;
        for (int i = 0; i < n; ++i) {
            ans = max({ans, leftLen[i], rightLen[i]});
            if (i > 0) {
                ans = max(ans, leftLen[i - 1] + 1);
            }
            if (i + 1 < n) {
                ans = max(ans, rightLen[i + 1] + 1);
            }
        }

        for (int i = 1; i + 1 < n; ++i) {
            long long diff = static_cast<long long>(nums[i + 1]) - nums[i - 1];
            if (diff % 2 == 0) {
                long long d = diff / 2;
                int leftPart = (i >= 2 && leftDiff[i - 1] == d) ? leftLen[i - 1] : 1;
                int rightPart = (i + 2 < n && rightDiff[i + 1] == d) ? rightLen[i + 1] : 1;
                ans = max(ans, leftPart + 1 + rightPart);
            }
        }

        return ans;
    }
};