class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();
        vector<int> freq(n + 1, 0);
        for (const auto& item : items) {
            freq[item[0]]++;
        }

        vector<int> multiples(n + 1, 0);
        for (int f = 1; f <= n; ++f) {
            if (freq[f] == 0) continue;
            for (int m = f; m <= n; m += f) {
                multiples[f] += freq[m];
            }
        }

        long long min_price = LLONG_MAX;
        for (const auto& item : items) {
            min_price = min(min_price, (long long)item[1]);
        }

        vector<pair<long long, long long>> batches;
        batches.reserve(n);

        for (const auto& item : items) {
            long long f = item[0];
            long long p = item[1];
            long long gain = multiples[f] - 1;
            if (gain > 0 && p < 2 * min_price) {
                batches.push_back({p, gain});
            }
        }

        sort(batches.begin(), batches.end());

        long long rem = budget;
        long long total_items = 0;

        for (const auto& [p, gain] : batches) {
            if (rem < p) break;
            long long can_buy = min(gain, rem / p);
            total_items += can_buy * 2;
            rem -= can_buy * p;
        }

        total_items += rem / min_price;
        return static_cast<int>(total_items);
    }
};