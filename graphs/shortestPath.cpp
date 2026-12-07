#include<iostream>
#include<vector>
#include<set>
using namespace std;
 


vector<int> shortestPath(int n, int m, vector<vector<int>>& edges) {
    const int INF = 1e9;
    vector<vector<vector<int>>> adj = adjecency(n, edges);

    vector<int> dist(n + 1, INF), parent(n + 1);
    for (int i = 1; i <= n; i++) parent[i] = i;

    set<pair<int,int>> st;               // {distance, node}
    dist[1] = 0;
    st.insert({0, 1});

    while (!st.empty()) {
        auto [d, u] = *st.begin();
        st.erase(st.begin());

        for (auto& it : adj[u]) {
            int v = it[0], w = it[1];
            if (d + w < dist[v]) {
                if (dist[v] != INF) st.erase({dist[v], v});
                dist[v] = d + w;
                parent[v] = u;           // remember how we reached v
                st.insert({dist[v], v});
            }
        }
    }

    if (dist[n] == INF) return {-1};

    // walk back from n to 1 using parent[]
    vector<int> path;
    int node = n;
    while (parent[node] != node) {
        path.push_back(node);
        node = parent[node];
    }
    path.push_back(1);
    reverse(path.begin(), path.end());

    path.insert(path.begin(), dist[n]);  // first element = total weight
    return path;
}

vector<vector<vector<int>>> adjecency(int n, vector<vector<int>> &edges){
    vector<vector<vector<int>>> ans(n+1);

    for(const auto& it:edges){
        ans[it[0]].push_back({it[1],it[2]});
        ans[it[1]].push_back({it[0],it[2]});
    }

    return ans;
}