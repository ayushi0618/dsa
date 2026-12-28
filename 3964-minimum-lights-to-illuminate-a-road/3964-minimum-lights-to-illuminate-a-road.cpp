class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = static_cast<int>(lights.size());
        vector<int> diff(n + 1, 0);

        for (int i = 0; i < n; ++i) {
            int v = lights[i];
            if (v > 0) {
                int l = max(0, i - v);
                int r = min(n - 1, i + v);
                diff[l] += 1;
                diff[r + 1] -= 1;
            }
        }

        vector<bool> lit(n, false);
        int cur = 0;
        for (int i = 0; i < n; ++i) {
            cur += diff[i];
            lit[i] = (cur > 0);
        }

        int ans = 0;
        for (int i = 0; i < n; ++i) {
            if (!lit[i]) {
                ans += 1;
                i += 2; // bulb at min(n - 1, i + 1) covers i, i + 1, i + 2
            }
        }

        return ans;
    }
};