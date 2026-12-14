#include <iostream>
#include <bits/stdc++.h>
using namespace std;


class Solution {
public:
    const int MOD = 1e9 + 7;

    int solve(vector<int>& dp, int n) {
        if (n == 0) {
            return 1;
        }

        if (dp[n] != -1) return dp[n];

        long long ways = 1LL * n * (2 * n - 1);

        return dp[n] = (solve(dp, n - 1) * ways) % MOD;
    }

    int countOrders(int n) {
        vector<int> dp(n + 1, -1);
        return solve(dp, n);
    }
};





class Solution {
public:
    int countOrders(int n) {
        const long long MOD = 1e9 + 7;

        vector<long long> dp(n + 1, 0);

        dp[0] = 1;

        for (int i = 1; i <= n; i++) {
            long long ways = 1LL * i * (2 * i - 1);

            dp[i] = (dp[i - 1] * ways) % MOD;
        }

        return dp[n];
    }
};





class Solution {
public:
    int countOrders(int n) {
        const long long MOD = 1e9 + 7;

        long long dp = 1;

        for (int i = 1; i <= n; i++) {
            dp = (dp * i * (2 * i - 1)) % MOD;
        }

        return dp;
    }
};





int main(){
    return 0;
}