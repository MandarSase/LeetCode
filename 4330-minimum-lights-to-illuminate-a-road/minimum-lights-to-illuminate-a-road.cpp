class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();

        vector<int> diff(n + 1, 0);

        // Calculate existing illumination ranges
        for(int i = 0; i < n; i++) {
            if(lights[i] > 0) {
                int l = max(0, i - lights[i]);
                int r = min(n - 1, i + lights[i]);

                diff[l]++;
                diff[r + 1]--;
            }
        }

        int ans = 0;
        int cover = 0;
        int reach = -1;

        for(int i = 0; i < n; i++) {
            cover += diff[i];

            // Existing bulbs illuminate this position
            if(cover > 0) {
                reach = max(reach, i);
            }
            // Position is uncovered and not covered by an added bulb
            else if(i > reach) {
                ans++;

                // Place additional bulb at i+1
                // It covers i, i+1, i+2
                reach = min(n - 1, i + 2);
            }
        }

        return ans;
    }
};