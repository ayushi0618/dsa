#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    long long maximumSaleItems(vector<vector<int>>& items, long long budget) {
        int n = static_cast<int>(items.size());
        int maxF = 0;
        long long minPrice = items[0][1];
        for (const auto& it : items) {
            maxF = max(maxF, it[0]);
            minPrice = min(minPrice, static_cast<long long>(it[1]));
        }

        vector<long long> freq(maxF + 1, 0);
        for (const auto& it : items) {
            freq[it[0]]++;
        }

        // Count how many distinct other items j (j != i) have factor[j] % factor[i] == 0
        vector<long long> factorGain(maxF + 1, 0);
        for (int d = 1; d <= maxF; ++d) {
            if (freq[d] == 0) continue;
            long long total = freq[d] - 1;
            for (int m = 2 * d; m <= maxF; m += d) {
                total += freq[m];
            }
            factorGain[d] = total;
        }

        struct ItemUnit {
            long long price;
            long long gain;
        };
        vector<ItemUnit> pool;
        pool.reserve(n);
        for (const auto& it : items) {
            pool.push_back({static_cast<long long>(it[1]), factorGain[it[0]]});
        }

        sort(pool.begin(), pool.end(), [](const ItemUnit& a, const ItemUnit& b) {
            return a.price < b.price;
        });

        long long totalItems = 0;

        // Only buy value-2 copies if their price beats buying copies at minPrice
        for (const auto& u : pool) {
            if (u.price >= 2 * minPrice) break;
            if (budget < u.price) break;
            if (u.gain > 0) {
                long long take = min(u.gain, budget / u.price);
                totalItems += take * 2;
                budget -= take * u.price;
            }
        }

        // Use remaining budget on the cheapest item (1 item per copy)
        if (budget >= minPrice) {
            totalItems += budget / minPrice;
        }

        return totalItems;
    }
};