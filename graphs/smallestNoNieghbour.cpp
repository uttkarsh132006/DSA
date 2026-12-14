#include<iostream>
#include<vector>
using namespace std;


//correct soln wriiten by me using dijkstra 
class Solution {
public:
    int findTheCity(int n, vector<vector<int>>& edges, int distanceThreshold) {
        vector<int> reach(n,0);   
        vector<vector<vector<int>>> adj(n);
        for(const auto& it:edges){
            adj[it[0]].push_back({it[1],it[2]});
            adj[it[1]].push_back({it[0],it[2]});
        }
        
        for(int i=0;i<n;i++){
            using T=pair<int,int>;
            priority_queue<T,vector<T>,greater<T>>pq;
            vector<int> dist(n,1e8);

            pq.push({0,i});
            dist[i]=0;

            while(!pq.empty()){
                auto [ds,node]=pq.top();
                pq.pop();

                if(ds>dist[node])continue;
                for(const auto& it:adj[node]){
                    if(dist[it[0]]>ds+it[1]){
                        dist[it[0]]=ds+it[1];
                        
                        pq.push({dist[it[0]],it[0]});
                    }
                }
            }

            for(int j=0;j<n;j++){
                if(dist[j]<=distanceThreshold){
                    reach[i]++;
                }
            }

            
        }
        int cnt=1e8;
        int result=0;
        for(int i=0;i<n;i++){
            if(reach[i]<=cnt){
                result=i;
                cnt=reach[i];
            }
        }

        return result;
    }
};

//cleaner version wriiten by claude
int findTheCity(int n, vector<vector<int>>& edges, int distanceThreshold) {
    vector<vector<pair<int,int>>> adj(n);
    for (const auto& e : edges) {
        adj[e[0]].push_back({e[1], e[2]});
        adj[e[1]].push_back({e[0], e[2]});
    }

    int best = INT_MAX, result = 0;
    using T = pair<int,int>;   // {distance, node}

    for (int i = 0; i < n; i++) {
        priority_queue<T, vector<T>, greater<T>> pq;
        vector<int> dist(n, INT_MAX);
        dist[i] = 0;
        pq.push({0, i});

        while (!pq.empty()) {
            auto [d, node] = pq.top();
            pq.pop();
            if (d > dist[node]) continue;

            for (auto [next, w] : adj[node]) {
                if (d + w < dist[next]) {
                    dist[next] = d + w;
                    pq.push({dist[next], next});
                }
            }
        }

        int count = 0;
        for (int x : dist)
            if (x <= distanceThreshold) count++;

        if (count <= best) {
            best = count;
            result = i;
        }
    }
    return result;
}



//by floyd warshell method

class Solution {
public:
    int findTheCity(int n, vector<vector<int>>& edges, int distanceThreshold) {
        vector<vector<int>>dist(n,vector<int>(n,1e9));

        for(const auto& it:edges){
            dist[it[0]][it[1]]=it[2];
            dist[it[1]][it[0]]=it[2];
        }
        for(int i=0;i<n;i++)dist[i][i]=0;

        for(int via=0;via<n;via++){
            for(int i=0;i<n;i++){
                if(dist[i][via]==1e8)continue;
                for(int j=0;j<n;j++){
                    if(dist[via][j]==1e8)continue;
                    dist[i][j]=min(dist[i][j],dist[i][via]+dist[via][j]);
                }
            }
        }

        int citymax=n;
        int res=-1;
        for(int city=0;city<n;city++){
            int cnt=0;
            for(int adjCity=0;adjCity<n;adjCity++){
                if(dist[city][adjCity]<=distanceThreshold)cnt++;
            }
            if(cnt<=citymax){
                citymax=cnt;
                res=city;
            }
        }
        
        return res;
    }
};