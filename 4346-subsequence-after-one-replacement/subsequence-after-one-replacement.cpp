
class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size();
        int m = t.size();

        if (n > m) return false;

        // next[i][c] = next occurrence of character c at or after i
        vector<vector<int>> next(m + 1, vector<int>(26, m));

        for (int i = m - 1; i >= 0; i--) {
            next[i] = next[i + 1];
            next[i][t[i] - 'a'] = i;
        }

        int dp0 = 0; // No replacement used
        int dp1 = 0; // One replacement used

        for (char ch : s) {
            int newDp0 = m + 1;
            int newDp1 = m + 1;

            // Match without replacement
            if (dp0 <= m) {
                int pos = next[dp0][ch - 'a'];

                if (pos < m)
                    newDp0 = pos + 1;
            }

            // Match using an already-used replacement
            if (dp1 <= m) {
                int pos = next[dp1][ch - 'a'];

                if (pos < m)
                    newDp1 = pos + 1;
            }

            // Use our one replacement at the current character
            if (dp0 < m) {
                newDp1 = min(newDp1, dp0 + 1);
            }

            dp0 = newDp0;
            dp1 = newDp1;
        }

        return dp0 <= m || dp1 <= m;
    }
};
