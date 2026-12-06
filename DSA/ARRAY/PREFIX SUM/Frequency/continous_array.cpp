#include <iostream>
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int findMaxLength(vector<int>& nums) {
        int n = nums.size();

        unordered_map<int , int>map;
        map[0] = -1;

        int maxlen = 0;
        int sum =0;

        for(int i = 0 ; i <n; i++){
            if(nums[i] == 0)sum++;
            else sum--;

            if( map.find(sum) != map.end()){
                maxlen = max(maxlen , i - map[sum]);
            }else{
                map[sum] = i;
            }
        }

        return maxlen;
        
    }
};



int main(){
    return 0;
}