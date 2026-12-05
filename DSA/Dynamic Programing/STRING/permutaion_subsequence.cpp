
#include <bits/stdc++.h>
using namespace std;

void solve(vector<int>& s, vector<int>& t, int n, int m) {

    vector<int> pos(n + 1);

    for (int i = 0; i < n; i++) {
        pos[s[i]] = i;
    }


    vector<int> arr;

    for (int i = 0; i < m; i++) {
        arr.push_back(pos[t[i]]);
    }

    vector<int> lis;
    vector<int> indices;
    vector<int> parent(m, -1);

    for (int i = 0; i < m; i++) {

        size_t idx = lower_bound(lis.begin(), lis.end(), arr[i]) - lis.begin();

        if (idx > 0) {
            parent[i] = indices[idx - 1];
        }

        // Update LIS
        if (idx == lis.size()) {
            lis.push_back(arr[i]);
            indices.push_back(i);
        }
        else {
            lis[idx] = arr[i];
            indices[idx] = i;
        }
    }

    vector<int> ans;

    int curr = indices.back();

    while (curr != -1) {
        ans.push_back(t[curr]);
        curr = parent[curr];
    }

    reverse(ans.begin(), ans.end());

    cout << ans.size() << "\n";

    for (int x : ans) {
        cout << x << " ";
    }

    cout << "\n";
}

int main() {

    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    cin >> n >> m;

    vector<int> s(n), t(m);

    for (int i = 0; i < n; i++) {
        cin >> s[i];
    }

    for (int i = 0; i < m; i++) {
        cin >> t[i];
    }

    solve(s, t, n, m);

    return 0;
}
