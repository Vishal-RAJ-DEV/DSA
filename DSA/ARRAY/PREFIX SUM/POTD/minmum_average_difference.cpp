#include <iostream>
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();

        vector<long long> prefix(n + 1, 0);

   
        for (int i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + nums[i];
        }

        long long totalSum = prefix[n];

        long long mindiff = LLONG_MAX;
        int idx = -1;

        for (int i = 0; i < n; i++) {

 
            long long leftSum = prefix[i + 1];
            long long leftAvg = leftSum / (i + 1);

            long long rightAvg = 0;

            if (i != n - 1) {
                long long rightSum = totalSum - leftSum;
                rightAvg = rightSum / (n - i - 1);
            }

            long long diff = abs(leftAvg - rightAvg);

            if (diff < mindiff) {
                mindiff = diff;
                idx = i;
            }
        }

        return idx;
    }
};



int main(){
    return 0;
}