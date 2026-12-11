#include<iostream>
#include<queue>
#include<vector>
#include<climits>
using namespace std;


//code that i wrote ablsoltue bullshit
int countPaths(int n, vector<vector<int>>& roads) {
        vector<vector<pair<int,int>>> adj(n);

        for(const auto& it:roads){
            adj[it[0]].push_back({it[1],it[2]});
            adj[it[1]].push_back({it[0],it[2]});
        } 

        vector<int> dist(n,1e9);
        dist[0]=0;

        using t=pair<int,int>;
        priority_queue<t,vector<t>,greater<t>>pq;
        pq.push({0,0});

        while(!pq.empty()){
            auto [ds,node]=pq.top();
            pq.pop();

            for(const auto& it:adj[node]){
                int adw=it.second;
                int nieghbour=it.first;

                if(ds+adw<dist[nieghbour]){
                    dist[nieghbour]=ds+adw;
                    pq.push({ds+adw,nieghbour});
                }
            }
        }

        int mini=dist[n-1];
        fill(dist.begin(),dist.end(),1e9);

        dist[0]=0;
        pq.push({0,0});
        int cnt=0;
        while(!pq.empty()){
            auto [ds,node]=pq.top();
            pq.pop();
            
            for(const auto& it:adj[node]){
                int adw=it.second;
                int nieghbour=it.first;
                if(ds+adw==mini&&nieghbour==n-1){
                    cnt++;
                }
                if(ds+adw<dist[nieghbour]){
                    dist[nieghbour]=ds+adw;
                    
                    pq.push({ds+adw,nieghbour});
                }
            }
        }

        return cnt;
    }


    //uses a ways array the intution is till the dist is less then the dist ist 1 and when equal to the previos 
    //one the ways  are added up
    int countPaths(int n, vector<vector<int>>& roads) {
         int MOD = 1e9 + 7;
        vector<vector<pair<int,int>>> adj(n);
        for (const auto& r : roads) {
            adj[r[0]].push_back({r[1], r[2]});
            adj[r[1]].push_back({r[0], r[2]});
        }

        vector<long long> dist(n, LLONG_MAX);
        vector<int> ways(n, 0);
        dist[0] = 0;
        ways[0] = 1;

        using T = pair<long long, int>;
        priority_queue<T, vector<T>, greater<T>> pq;
        pq.push({0, 0});

        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();
            if (d > dist[u]) continue;           // stale entry

            for (auto [v, w] : adj[u]) {
                long long nd = d + w;
                if (nd < dist[v]) {              // strictly shorter: reset count
                    dist[v] = nd;
                    ways[v] = ways[u];
                    pq.push({nd, v});
                } else if (nd == dist[v]) {      // equally short: add count
                    ways[v] = (ways[v] + ways[u]) % MOD;
                }
            }
        }
        return ways[n - 1];
    }