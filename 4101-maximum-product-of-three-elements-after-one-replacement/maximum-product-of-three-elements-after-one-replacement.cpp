class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        int n = nums.size();
        vector<long long> a;

        for(int i = 0; i < n; i++) {
            a.push_back(abs((long long)nums[i]));
        }

        sort(a.begin(), a.end());

        long long ans = a[n-2] * a[n-1] * 100000LL;

        return ans;
    }
};