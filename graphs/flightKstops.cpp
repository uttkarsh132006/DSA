#include<iostream>
#include<vector>
#include<climits>
#include<queue>
using namespace std;


//accepted soln
class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {

        int V=n;

        vector<vector<vector<int>>> adj(V);

        for(const auto& it:flights){
            adj[it[0]].push_back({it[1],it[2]});
        }

        using T=tuple<int,int,int>;
        queue<T>pq;//didn,t used priority queue cause we are using stopsa the main thing and 
        //in bfs stops go level wise so it will be ok to use queue and it will remove the 
        //extra logn time taken by priority queue

        vector<int> cost(V,INT_MAX);

        pq.push({0,src,0});
         
        cost[src]=0;

        while(!pq.empty()){
            auto [stops,node,costW]=pq.front();
            pq.pop();

            if(stops>k)continue;    //here
            for(const auto& it:adj[node]){
                int adN=it[0];
                int edw=it[1];

                if(costW+edw<cost[adN]&&stops<=k){// claude said we can remove this stops check because we are checking it on the top 
                    cost[adN]=costW+edw;
                    pq.push({stops+1,adN,cost[adN]});
                }
            }


        }

        return cost[dst]==INT_MAX?-1:cost[dst];
    }

};