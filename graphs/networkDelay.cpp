#include<iostream>
#include<vector>
using namespace std;


//correct code written by me using dijkstra
class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        vector<vector<pair<int,int>>> adj(n+1);

        for(const auto& it:times){
            adj[it[0]].push_back({it[1],it[2]});
        }

        vector<int>dist(n+1,1e8);
        dist[k]=0;
        using T=pair<int,int>;
        priority_queue<T,vector<T>,greater<T>>pq;

        pq.push({0,k});

        while(!pq.empty()){
            auto [ds,node]=pq.top();
            pq.pop();

            if(ds>dist[node])continue;

            for(const auto& it:adj[node]){
                if(dist[it.first]>ds+it.second){
                    dist[it.first]=ds+it.second;
                    pq.push({dist[it.first],it.first});
                }
            }
        }
        int res=INT_MIN;
        for(int i=1;i<=n;i++){
            if(dist[i]==1e8){
                return -1;
            }
            
            if(dist[i]>res)res=dist[i];

        }

        return res;
    }
};