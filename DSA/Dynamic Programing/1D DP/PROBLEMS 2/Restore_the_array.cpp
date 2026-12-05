#include <iostream>
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    const int MOD = 1e9 + 7;
    vector<int> dp;

    int solve(int i, string& s, int k) {

        // Base case: Successfully partitioned entire string
        if (i == s.size())
            return 1;

        // Invalid number: leading zero
        if (s[i] == '0')
            return 0;

        // Already calculated
        if (dp[i] != -1)
            return dp[i];

        long long num = 0;
        long long ways = 0;

        // Generate possible numbers starting at index i
        for (int j = i; j < s.size(); j++) {

            num = num * 10 + (s[j] - '0');

            // Number exceeds k
            if (num > k)
                break;

            // Recursively process remaining string
            ways = (ways + solve(j + 1, s, k)) % MOD;
        }

        return dp[i] = ways;
    }

    int numberOfArrays(string s, int k) {
        dp.assign(s.size(), -1);

        return solve(0, s, k);
    }
};


class Solution {
public:
    int numberOfArrays(string s, int k) {
        const int MOD = 1e9 + 7;
        int n = s.size();

        vector<int> dp(n + 1, 0);

        // Base case: One way to partition an empty string
        dp[n] = 1;

        // Process the string from right to left
        for (int i = n - 1; i >= 0; i--) {

            // Numbers cannot start with zero
            if (s[i] == '0')
                continue;

            long long num = 0;

            // Generate possible numbers starting at index i
            for (int j = i; j < n; j++) {

                num = num * 10 + (s[j] - '0');

                // Number exceeds k
                if (num > k)
                    break;

                // Add the ways to partition the remaining substring
                dp[i] = (dp[i] + dp[j + 1]) % MOD;
            }
        }

        return dp[0];
    }
};




int main(){
    return 0;
}