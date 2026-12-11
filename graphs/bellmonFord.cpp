#include<iostream>
#include<queue>
#include<vector>
using namespace std;


class Solution {
  public:
    vector<int> bellmanFord(int V, vector<vector<int>>& edges, int src) {
        // Code here
        vector<int> dist(V,1e8);
        dist[src]=0;
        for(int i=1;i<V;i++){ //we do the relaxation n-1 times cause it the most we neeed to get the shortest
            for(const auto& it:edges){
                int v=it[0],u=it[1],wt=it[2];
                if(dist[v]!=1e8&&dist[v]+wt<dist[u]){
                    dist[u]=dist[v]+wt;
                }
            }
        }
        
        //last relaxation
        for(const auto& it:edges){
            int v=it[0],u=it[1],wt=it[2];
            if(dist[v]!=1e8&&dist[v]+wt<dist[u]){
                return {-1};
            }
        }
        
        return dist;
    }
};
