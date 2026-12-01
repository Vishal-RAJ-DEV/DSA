#include <iostream>
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int maxHeight(vector<vector<int>>& cuboids) {
        int n = cuboids.size();

        // Step 1: Sort dimensions of every cuboid
        for (auto &c : cuboids) {
            sort(c.begin(), c.end());
        }

        // Step 2: Sort all cuboids
        sort(cuboids.begin(), cuboids.end());

        // Step 3: DP initialization
        vector<int> dp(n);

        int ans = 0;

        for (int i = 0; i < n; i++) {

            // Current cuboid's height
            dp[i] = cuboids[i][2];

            // Step 4: Check previous cuboids
            for (int j = 0; j < i; j++) {

                // Check whether cuboid j can be placed on cuboid i
                if (cuboids[j][0] <= cuboids[i][0] &&
                    cuboids[j][1] <= cuboids[i][1] &&
                    cuboids[j][2] <= cuboids[i][2]) {

                    dp[i] = max(dp[i], dp[j] + cuboids[i][2]);
                }
            }

            ans = max(ans, dp[i]);
        }

        return ans;
    }
};



class Solution {
public:
    int solve(int i, vector<vector<int>>& cuboids, vector<int>& dp) {

        if (dp[i] != -1) {
            return dp[i];
        }

        // Current cuboid's height
        int ans = cuboids[i][2];

        // Check all previous cuboids
        for (int j = 0; j < i; j++) {

            // Check if cuboid j can be placed on cuboid i
            if (cuboids[j][0] <= cuboids[i][0] &&
                cuboids[j][1] <= cuboids[i][1] &&
                cuboids[j][2] <= cuboids[i][2]) {

                ans = max(ans, solve(j, cuboids, dp) + cuboids[i][2]);
            }
        }

        return dp[i] = ans;
    }

    int maxHeight(vector<vector<int>>& cuboids) {

        int n = cuboids.size();

        // Step 1: Sort dimensions of each cuboid
        for (auto &c : cuboids) {
            sort(c.begin(), c.end());
        }

        // Step 2: Sort all cuboids
        sort(cuboids.begin(), cuboids.end());

        // Step 3: Memoization array
        vector<int> dp(n, -1);

        int ans = 0;

        // Step 4: Find maximum stack height
        for (int i = 0; i < n; i++) {
            ans = max(ans, solve(i, cuboids, dp));
        }

        return ans;
    }
};


int main(){
    return 0;
}