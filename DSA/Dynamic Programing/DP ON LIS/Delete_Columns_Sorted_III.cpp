#include <iostream>
#include <bits/stdc++.h>
using namespace std;


class Solution {
public:
    int minDeletionSize(vector<string>& strs) {
        int n = strs.size();
        int m = strs[0].size();

        vector<int> dp(m, 1);

        int longest = 1;

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < i; j++) {

                bool compatible = true;

                for (int row = 0; row < n; row++) {
                    if (strs[row][j] > strs[row][i]) {
                        compatible = false;
                        break;
                    }
                }

                if (compatible) {
                    dp[i] = max(dp[i], dp[j] + 1);
                }
            }

            longest = max(longest, dp[i]);
        }

        return m - longest;
    }
};

class Solution {
public:
    int solve(int i, vector<string>& strs, vector<int>& dp) {
        if (dp[i] != -1) {
            return dp[i];
        }

        int ans = 1;

        for (int j = 0; j < i; j++) {
            bool compatible = true;

            for (int row = 0; row < strs.size(); row++) {
                if (strs[row][j] > strs[row][i]) {
                    compatible = false;
                    break;
                }
            }

            if (compatible) {
                ans = max(ans, 1 + solve(j, strs, dp));
            }
        }

        return dp[i] = ans;
    }

    int minDeletionSize(vector<string>& strs) {
        int m = strs[0].size();

        vector<int> dp(m, -1);

        int longest = 0;

        for (int i = 0; i < m; i++) {
            longest = max(longest, solve(i, strs, dp));
        }

        return m - longest;
    }
};

int main(){
    return 0;
}