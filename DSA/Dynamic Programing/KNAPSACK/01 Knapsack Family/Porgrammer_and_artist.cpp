#include <bits/stdc++.h>
using namespace std;
    
long long solve(vector<pair<int, int>>& v, int i, int a, int b,
                vector<vector<vector<long long>>>& dp) {
    if (a == 0 && b == 0) return 0;
    if (i == (int)v.size()) return LLONG_MIN / 4;

    long long& ans = dp[i][a][b];
    if (ans != LLONG_MIN) return ans;

    ans = solve(v, i + 1, a, b, dp);

    if (a > 0)
        ans = max(ans, v[i].first + solve(v, i + 1, a - 1, b, dp));

    if (b > 0) 
        ans = max(ans, v[i].second + solve(v, i + 1, a, b - 1, dp));

    return ans;
}

void solve() {
    int a , b , n;
    cin>>a>>b>>n;
    vector<pair<int,int>> v(n);
    for(int i = 0; i < n; i++) {
        cin>>v[i].first>>v[i].second;
    }

    vector<vector<vector<long long>>> dp(n + 1, vector<vector<long long>>(a + 1, vector<long long>(b + 1, LLONG_MIN)));
    long long ans = solve(v, 0, a, b, dp);


    cout<<ans<<endl;
}

int main() {
    int t = 1;

    while (t--) {
        solve();
    }

    return 0;
}