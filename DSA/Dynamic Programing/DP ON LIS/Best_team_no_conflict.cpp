#include <iostream>
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int bestTeamScore(vector<int>& scores, vector<int>& ages) {
        int n = scores.size();

        vector<pair<int, int>> players;

        for(int i = 0; i < n; i++) {
            players.push_back({ages[i], scores[i]});
        }

        sort(players.begin(), players.end());

        vector<int> dp(n, 0);
        int ans = 0;

        for(int i = 0; i < n; i++) {
            dp[i] = players[i].second;

            for(int j = 0; j < i; j++) {
                if(players[j].second <= players[i].second) {
                    dp[i] = max(dp[i], dp[j] + players[i].second);
                }
            }

            ans = max(ans, dp[i]);
        }

        return ans;
    }
};



class Solution {
public:
    int solve(int i, vector<pair<int,int>>& players, vector<int>& dp) {
        if(dp[i] != -1) return dp[i];

        dp[i] = players[i].second;

        for(int j = 0; j < i; j++) {
            if(players[j].second <= players[i].second) {
                dp[i] = max(dp[i], solve(j, players, dp) + players[i].second);
            }
        }

        return dp[i];
    }

    int bestTeamScore(vector<int>& scores, vector<int>& ages) {
        int n = scores.size();

        vector<pair<int,int>> players;

        for(int i = 0; i < n; i++) {
            players.push_back({ages[i], scores[i]});
        }

        sort(players.begin(), players.end());

        vector<int> dp(n, -1);
        int ans = 0;

        for(int i = 0; i < n; i++) {
            ans = max(ans, solve(i, players, dp));
        }

        return ans;
    }
};





int main(){
    return 0;
}