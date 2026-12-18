#include <vector>
#include <algorithm>
#include <limits>
using namespace std;

class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = static_cast<int>(nums.size());
        vector<long long> prefNums(n + 1, 0), prefCost(n + 1, 0);

        for (int i = 0; i < n; ++i) {
            prefNums[i + 1] = prefNums[i] + nums[i];
            prefCost[i + 1] = prefCost[i] + cost[i];
        }

        const long long INF = numeric_limits<long long>::max() / 4;
        // dp[i] = min cost to partition nums[i..n-1] starting with a new subarray at i
        vector<long long> dp(n + 1, INF);
        dp[n] = 0;

        long long totalCost = prefCost[n];

        for (int l = n - 1; l >= 0; --l) {
            long long best = INF;
            for (int r = l; r < n; ++r) {
                long long curCost = (prefNums[r + 1] + k) * (prefCost[r + 1] - prefCost[l]);
                long long shiftPenalty = 1LL * k * (totalCost - prefCost[r + 1]);
                best = min(best, curCost + shiftPenalty + dp[r + 1]);
            }
            dp[l] = best;
        }

        return dp[0];
    }
};