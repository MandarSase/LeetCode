class Solution {
    int n, m, offset, width;
    vector<int8_t> dp;
    string a, b;

    int getNext(const string& s, int i) {
        while(i < (int)s.size() && isdigit(s[i]))
            i++;
        return i;
    }

    int getNums(const string& s, int i, int j, int nums[]) {
        int len = j - i;
        int x = 0;

        for(int k = i; k < j; k++)
            x = x * 10 + (s[k] - '0');

        int cnt = 0;
        nums[cnt++] = x;

        if(len == 2) {
            nums[cnt++] = (s[i] - '0') + (s[i+1] - '0');
        }
        else if(len == 3) {
            nums[cnt++] = (s[i] - '0') +
                          (s[i+1] - '0') * 10 +
                          (s[i+2] - '0');

            nums[cnt++] = (s[i] - '0') * 10 +
                          (s[i+1] - '0') +
                          (s[i+2] - '0');

            nums[cnt++] = (s[i] - '0') +
                          (s[i+1] - '0') +
                          (s[i+2] - '0');
        }

        return cnt;
    }

    int getBound(const string& s) {
        int sum = 0;

        for(int i = 0; i < (int)s.size();) {
            if(isdigit(s[i])) {
                int j = getNext(s, i);
                int x = 0;

                for(int k = i; k < j; k++)
                    x = x * 10 + (s[k] - '0');

                sum += x;
                i = j;
            }
            else {
                i++;
            }
        }

        return sum;
    }

    bool dfs(int i, int j, int diff) {
        if(i == n && j == m)
            return diff == 0;

        size_t idx = ((size_t)i * (m + 1) + j) * width
                     + diff + offset;

        if(dp[idx] != -1)
            return dp[idx];

        bool ans = false;

        // Expand digits in s1
        if(i < n && isdigit(a[i])) {
            int next = getNext(a, i);
            int nums[4];

            int cnt = getNums(a, i, next, nums);

            for(int k = 0; k < cnt; k++) {
                if(dfs(next, j, diff + nums[k])) {
                    ans = true;
                    break;
                }
            }
        }

        // Expand digits in s2
        else if(j < m && isdigit(b[j])) {
            int next = getNext(b, j);
            int nums[4];

            int cnt = getNums(b, j, next, nums);

            for(int k = 0; k < cnt; k++) {
                if(dfs(i, next, diff - nums[k])) {
                    ans = true;
                    break;
                }
            }
        }

        // Extra wildcard positions in s1
        else if(diff > 0) {
            if(j < m)
                ans = dfs(i, j + 1, diff - 1);
        }

        // Extra wildcard positions in s2
        else if(diff < 0) {
            if(i < n)
                ans = dfs(i + 1, j, diff + 1);
        }

        // Match literal characters
        else {
            if(i < n && j < m && a[i] == b[j])
                ans = dfs(i + 1, j + 1, 0);
        }

        return dp[idx] = ans;
    }

public:
    bool possiblyEquals(string s1, string s2) {
        a = s1;
        b = s2;

        n = a.size();
        m = b.size();

        offset = getBound(a) + getBound(b);
        width = 2 * offset + 1;

        dp.assign((size_t)(n + 1) * (m + 1) * width, -1);

        return dfs(0, 0, 0);
    }
};