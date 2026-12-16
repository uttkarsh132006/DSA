#include<iostream>
#include<queue>
#include<vector>
#include<climits>
using namespace std;

class Solution {
  public:
    int primMST(vector<vector<vector<int>>> &adj) {
        // code here
        int V=adj.size();
        
        vector<pair<int,int>> mst;
        
        vector<bool> vis(V,false);
        
        using T=tuple<int,int,int>;
        priority_queue<T,vector<T>,greater<T>>pq;
        
        pq.push({0,0,-1});
        int sum=0;
        while(!pq.empty()){
            auto it=pq.top();
            int ds=get<0>(it);
            int node=get<1>(it);
            int parent=get<2>(it);
            pq.pop();
            
            if(vis[node])continue;
            
            vis[node]=true;
            if(parent!=-1)mst.push_back({parent,node});//creating the node list of the min spanning tree
            sum+=ds;
            
            for(const auto& it:adj[node]){
                if(!vis[it[0]]){
                    pq.push({it[1],it[0],node});
                }
            }
        }
        
        return sum;
        
    }
};