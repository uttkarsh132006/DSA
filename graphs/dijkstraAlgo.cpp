#include<iostream>
#include<vector>
#include<queue>
#include<set>
using namespace std;


// dijkstra algorithm only is applicable on directed and indirected graphs 
//whith no negative wieghtds becasue the algo gets in to the infinite loop 



//soln byn priority queue
class Solution{
public:
    vector<int> dijkstra(int V, vector<vector<int>> edges, int S) {
         
        vector<int>dist(V,INT_MAX);
        dist[S]=0;
        vector<vector<vector<int>>> adj=adjecency(V,edges);
        priority_queue<
            pair<int,int>,
            vector<pair<int,int>>,
            greater<pair<int,int>>
        > pq;

        pq.push({0,S});

        while(!pq.empty()){
            auto [l,k]=pq.top();
            pq.pop();

            for(const auto& it:adj[k]){
                if(dist[it[0]]>l+it[1]){
                    dist[it[0]]=l+it[1];
                    pq.push({dist[it[0]],it[0]});
                }
            }



        }
        return dist;

    }
    vector<vector<vector<int>>> adjecency(int V, vector<vector<int>>& edges){
        vector<vector<vector<int>>> ans(V);

        for(const auto& it:edges){
            ans[it[0]].push_back({it[1],it[2]});
        }

        return ans;

    }
};


//whith set 
//better than priority queue 
#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;

vector<int> dijkstra(int src, int n, vector<vector<pair<int,int>>> &adj) {
    vector<int> dist(n, INF);
    set<pair<int,int>> st;          // {distance, node}

    dist[src] = 0;
    st.insert({0, src});

    while (!st.empty()) {
        auto [d, u] = *st.begin();  // node with smallest distance
        st.erase(st.begin());

        for (auto [v, w] : adj[u]) {
            if (dist[u] + w < dist[v]) {
                // remove the old entry if v was already in the set
                if (dist[v] != INF)
                    st.erase({dist[v], v});

                dist[v] = dist[u] + w;
                st.insert({dist[v], v});
            }
        }
    }
    return dist;
}

 