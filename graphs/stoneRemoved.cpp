#include<iostream>
#include<vector>
#include<unordered_map>
using namespace std;

class MyDSU {
    // define your DSU
    vector<int>rank,parent,size;
    
  public:
    MyDSU(int n) {
        // code here
        rank.resize(n,0);
        parent.resize(n);
        size.resize(n,1);
        for(int i=0;i<n;i++){
            parent[i]=i;
        }
    }

    int find(int x) {
        
        // code here
        if(x==parent[x])return x;
        return parent[x]=find(parent[x]);
    }

        
    void unionSet(int x, int y) {
        // code here
        
        int ulp_x=find(x);
        int ulp_y=find(y);
        if(ulp_x==ulp_y)return;
        
        if(rank[ulp_x]<rank[ulp_y]){
            parent[ulp_x]=ulp_y;
        }
        else if(rank[ulp_x]>rank[ulp_y]){
            parent[ulp_y]=ulp_x;
        }
        else{
            parent[ulp_y]=ulp_x;
            rank[ulp_x]++;
        }
    }
    //union by size
    void unionBySize(int u, int v) {
        int ulp_u = find(u) ;
        int ulp_v = find(v);
        if (ulp_u == ulp_v)
            return;
        if (size[ulp_u] < size[ulp_v]) {
            parent [ulp_u] = ulp_v;
            size[ulp_v] += size[ulp_u];
        }
        else {
            parent [ulp_v] = ulp_u;
            size[ulp_u] += size[ulp_v];
        }
    }
    
     
};

class Solution {
public:
    int removeStones(vector<vector<int>>& stones) {
        int maxRow=0;
        int maxCol=0;

        for(auto it:stones){
            maxRow=max(maxRow,it[0]);
            maxCol=max(maxCol,it[1]);
        }

        MyDSU ds(maxRow+maxCol+2);
        unordered_map<int,int> stoneNode; //to get hte number of componenets
        for(auto it:stones){
            int nodeR=it[0];
            int nodeC=it[1]+maxRow+1;
            ds.unionBySize(nodeR,nodeC);

            stoneNode[nodeR]=1;
            stoneNode[nodeC]=1;

        }

        int cnt=0;
        for(auto it:stoneNode){
            if(ds.find(it.first)==it.first){
                cnt++;
            }
        }

        return stones.size()-cnt;
    }
};