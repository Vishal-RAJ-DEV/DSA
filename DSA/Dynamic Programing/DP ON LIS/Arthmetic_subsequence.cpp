#include <iostream>
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int longestSubsequence(vector<int>& arr, int difference) {
        int n = arr.size();
        vector<int>dp( n , 1);

        int ans = 1;

        for(int i = 0 ; i < n ; i++){
            for(int j = 0 ; j<i ; j++){
                if((arr[i] - arr[j]) == difference){
                    dp[i] = max( dp[i] , dp[j] + 1);
                }
            }
            ans = max( ans , dp[i]);
        }


        return ans;
    }
};



class Solution {
public:
    int solve(int i, vector<int>& arr, int difference, vector<int>& dp) {
        if(dp[i] != -1) return dp[i];

        dp[i] = 1;

        for(int j = 0; j < i; j++) {
            if(arr[i] - arr[j] == difference) {
                dp[i] = max(dp[i], solve(j, arr, difference, dp) + 1);
            }
        }

        return dp[i];
    }

    int longestSubsequence(vector<int>& arr, int difference) {
        int n = arr.size();

        vector<int> dp(n, -1);
        int ans = 1;

        for(int i = 0; i < n; i++) {
            ans = max(ans, solve(i, arr, difference, dp));
        }

        return ans;
    }
};



class Solution {
public:
    int longestSubsequence(vector<int>& arr, int difference) {
        unordered_map<int, int> dp;
        int ans = 0;

        for(int x : arr) {
            int prev = x - difference;

            dp[x] = dp[prev] + 1;

            ans = max(ans, dp[x]);
        }

        return ans;
    }
};





int main(){
    return 0;
}