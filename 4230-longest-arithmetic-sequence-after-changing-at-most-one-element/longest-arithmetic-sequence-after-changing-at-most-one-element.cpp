class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();

        vector<int> left(n, 1), right(n, 1);

        // Left DP
        for(int i = 1; i < n; i++) {
            left[i] = 2;

            if(i >= 2 &&
               (long long)nums[i] - nums[i-1] ==
               (long long)nums[i-1] - nums[i-2]) {
                left[i] = left[i-1] + 1;
            }
        }

        // Right DP
        for(int i = n-2; i >= 0; i--) {
            right[i] = 2;

            if(i+2 < n &&
               (long long)nums[i+1] - nums[i] ==
               (long long)nums[i+2] - nums[i+1]) {
                right[i] = right[i+1] + 1;
            }
        }

        int ans = 2;

        for(int i = 0; i < n; i++) {
            ans = max(ans, left[i]);
            ans = max(ans, right[i]);
        }

        // Try replacing each element
        for(int i = 0; i < n; i++) {

            if(i > 0)
                ans = max(ans, left[i-1] + 1);

            if(i < n-1)
                ans = max(ans, right[i+1] + 1);

            // Connect left and right
            if(i > 0 && i < n-1) {

                long long diff =
                    (long long)nums[i+1] - nums[i-1];

                if(diff % 2 == 0) {

                    long long d = diff / 2;

                    int l = 1, r = 1;

                    if(i >= 2 &&
                       (long long)nums[i-1] - nums[i-2] == d) {
                        l = left[i-1];
                    }

                    if(i+2 < n &&
                       (long long)nums[i+2] - nums[i+1] == d) {
                        r = right[i+1];
                    }

                    ans = max(ans, l + 1 + r);
                }
            }
        }

        return ans;
    }
};