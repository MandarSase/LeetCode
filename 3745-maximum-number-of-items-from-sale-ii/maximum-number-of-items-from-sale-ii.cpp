
class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();

        // Step 1: Find maximum factor and minimum price
        int maxFactor = 0;
        long long minPrice = LLONG_MAX;

        for (auto &it : items) {
            maxFactor = max(maxFactor, it[0]);
            minPrice = min(minPrice, (long long)it[1]);
        }

        // Step 2: Count frequency of each factor
        vector<int> freq(maxFactor + 1, 0);

        for (auto &it : items) {
            freq[it[0]]++;
        }

        // Step 3: Count items whose factors are multiples
        for (int i = 1; i <= maxFactor; i++) {
            for (int j = 2 * i; j <= maxFactor; j += i) {
                freq[i] += freq[j];
            }
        }

        // Step 4: Sort items by price
        sort(items.begin(), items.end(),
             [](const vector<int>& a, const vector<int>& b) {
                 return a[1] < b[1];
             });

        // Step 5: Greedily purchase items with bonus value
        long long ans = 0;
        long long remaining = budget;

        for (auto &it : items) {
            int factor = it[0];
            long long price = it[1];

            // No benefit compared to buying cheapest items
            if (price > 2 * minPrice) {
                break;
            }

            // Number of possible free items
            long long gain = freq[factor] - 1;

            // Number of boosted purchases we can afford
            long long take = min(gain, remaining / price);

            ans += take * 2;
            remaining -= take * price;
        }

        // Step 6: Spend remaining budget on cheapest items
        ans += remaining / minPrice;

        return (int)ans;
    }
};
