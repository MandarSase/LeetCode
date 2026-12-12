class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long maxi1 = 0, maxi2 = 0;

        for(int x : nums) {
            long long val = abs((long long)x);

            if(val >= maxi1) {
                maxi2 = maxi1;
                maxi1 = val;
            }
            else if(val > maxi2) {
                maxi2 = val;
            }
        }

        return maxi1 * maxi2 * 100000LL;
    }
};