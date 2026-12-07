#include <iostream>
#include <bits/stdc++.h>
using namespace std;

class DSU {
public:
    vector<int> parent, sz;

    DSU(int n) {
        parent.resize(n);
        sz.assign(n, 1);

        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
    }

    int find(int x) {
        if (parent[x] == x) {
            return x;
        }

        return parent[x] = find(parent[x]);
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);

        if (a == b) return;

        if (sz[a] < sz[b]) {
            swap(a, b);
        }

        parent[b] = a;
        sz[a] += sz[b];
    }
};
class Solution {
public:
    int minOperations(vector<int>& nums) {
        int n = nums.size();
        unordered_map<int , int>mpp;

        for(int i=0; i< n ;i++){
            if(!mpp.count(nums[i])){
                mpp[nums[i]] = mpp.size();
            }
        }


        int k = mpp.size();
        DSU dsu(k);

        int i = 0 ; 
        int j = n -1;

        while(i <j){
            if(nums[i] != nums[j]){
                dsu.unite(mpp[nums[i]] , mpp[nums[j]]);
            }
            i++;
            j--;

        }


        int component = 0;

        for(int x = 0 ; x < k ; x++){
            if(dsu.find(x) == x){
                component++;
            }
        }

        return k - component;

        


    }
};


int main(){
    return 0;
}