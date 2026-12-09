class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        int n = static_cast<int>(s.size());
        int m = static_cast<int>(sub.size());
        if (m > n) {
            return false;
        }

        bool canMap[128][128];
        for (int r = 0; r < 128; ++r) {
            for (int c = 0; c < 128; ++c) {
                canMap[r][c] = (r == c);
            }
        }

        int mapSize = static_cast<int>(mappings.size());
        for (int idx = 0; idx < mapSize; ++idx) {
            unsigned char oldCh = static_cast<unsigned char>(mappings[idx][0]);
            unsigned char newCh = static_cast<unsigned char>(mappings[idx][1]);
            canMap[oldCh][newCh] = true;
        }

        for (int i = 0; i <= n - m; ++i) {
            bool matched = true;
            for (int j = 0; j < m; ++j) {
                unsigned char fromCh = static_cast<unsigned char>(sub[j]);
                unsigned char toCh = static_cast<unsigned char>(s[i + j]);
                if (!canMap[fromCh][toCh]) {
                    matched = false;
                    break;
                }
            }
            if (matched) {
                return true;
            }
        }

        return false;
    }
};