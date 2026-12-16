#include<iostream>
#include<queue>
#include<vector>
#include<climits>
using namespace std;


//concept of mst

//correct soln written by me
class Solution {
public:
    int minCostConnectPoints(vector<vector<int>>& points) {
        int n=points.size();

        vector<tuple<int,int,int>> pointer;//point to make it to get the index of each point

        int cnt = 0;
        for(const auto& it : points) {
            pointer.push_back({cnt++, it[0], it[1]});
        }
        vector<vector<pair<int,int>>> adj(n);
        
        for(const auto& parent: pointer){
            for(const auto& child:pointer){
                if(get<0>(parent)==get<0>(child))continue;
                
                int weight = abs(get<1>(parent) - get<1>(child))
                            + abs(get<2>(parent) - get<2>(child));
                adj[get<0>(parent)].push_back({get<0>(child),weight});
            }
        }

        vector<bool>vis(n,false);
        int sum=0;
        using T=pair<int,int>;
        priority_queue<T,vector<T>,greater<T>>pq;
        pq.push({0,0});

        while(!pq.empty()){
            auto [wieght,node]=pq.top();
            pq.pop();

            if(vis[node])continue;

            vis[node]=true;
            sum+=wieght;
            for(const auto& it:adj[node]){
                int to=it.first;
                int ds=it.second;
                if(!vis[to]){
                    pq.push({ds,to});
                }
            }
        }

        return sum;
    }
};

//brusshed up claude version

class Solution {
public:
    int minCostConnectPoints(vector<vector<int>>& points) {
        int n = points.size();

        vector<vector<pair<int,int>>> adj(n);   // {neighbor, weight}
        for (auto& list : adj) list.reserve(n - 1);

        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                int w = abs(points[i][0] - points[j][0])
                      + abs(points[i][1] - points[j][1]);
                adj[i].push_back({j, w});
                adj[j].push_back({i, w});
            }
        }

        vector<bool> vis(n, false);
        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;
        pq.push({0, 0});
        int sum = 0;

        while (!pq.empty()) {
            auto [w, node] = pq.top();
            pq.pop();

            if (vis[node]) continue;
            vis[node] = true;
            sum += w;

            for (auto [to, cost] : adj[node])
                if (!vis[to]) pq.push({cost, to});
        }
        return sum;
    }
};

//the point is the in a complete graph we do not need the adj list which will take the extraspace 
//we can do the lookup in the run time only inn complete graph

int minCostConnectPoints(vector<vector<int>>& points) {
    int n = points.size();
    vector<int> minDist(n, INT_MAX);
    vector<bool> vis(n, false);
    minDist[0] = 0;
    int sum = 0;

    for (int step = 0; step < n; step++) {
        int u = -1;
        for (int i = 0; i < n; i++)          // pick cheapest unvisited
            if (!vis[i] && (u == -1 || minDist[i] < minDist[u]))
                u = i;

        vis[u] = true;
        sum += minDist[u];

        for (int v = 0; v < n; v++) {        // update neighbors
            if (!vis[v]) {
                int w = abs(points[u][0] - points[v][0])
                      + abs(points[u][1] - points[v][1]);
                minDist[v] = min(minDist[v], w);
            }
        }
    }
    return sum;
}