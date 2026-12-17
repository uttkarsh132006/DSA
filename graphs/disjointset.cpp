#include<iostream>
#include<queue>
#include<vector>
#include<climits>
using namespace std;


//union by rank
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


