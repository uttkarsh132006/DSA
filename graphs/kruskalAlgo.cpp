#include<iostream>
#include<vector>
#include<queue>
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

//to check is the mst is possible or not count the number of edges in must v-1 if not no mst is possible
class Solution {
  public:
    int kruskalsMST(int V, vector<vector<int>> &edges) {
        // code here
        MyDSU ds(V);
        for(auto& it:edges){
            reverse(it.begin(),it.end());
        }
        sort(edges.begin(),edges.end());
        int msW=0;
        
        for(const auto& it:edges){
            int u=it[1];
            int v=it[2];
            int w=it[0];
            
            if(ds.find(u)!=ds.find(v)){
                ds.unionBySize(u,v);
                msW+=w;
            }
        }
        
        return msW;
    }
};
