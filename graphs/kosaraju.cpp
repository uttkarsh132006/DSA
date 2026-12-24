#include<iostream>
#include<vector>
#include<stack>
using namespace std;

//to count no of scc
class Solution {
public:
    vector<string> maxNumOfSubstrings(string s) {
        int n = s.size();
        vector<int> first(26, n), last(26, -1);


        for (int i = 0; i < n; i++) {
            int c = s[i] - 'a';
            first[c] = min(first[c], i);
            last[c] = max(last[c], i);
        }

        vector<vector<int>> adj(26);
        for (int u = 0; u < 26; u++) {
            if (last[u] == -1) continue; // u not in s
            vector<bool> added(26, false);
            for (int i = first[u]; i <= last[u]; i++) {
                int v = s[i] - 'a';
                if (v != u && !added[v]) {
                    adj[u].push_back(v);
                    added[v] = true;
                }
            }
        }

         vector<bool>vis(26,0);
        stack<int>st;
        for(int i=0;i<26;i++){
            if(!vis[i]){
                dfs(i,vis,adj,st);
            }
        }

        //rev
        vector<vector<int>> adjT(26);
        for(int i=0;i<26;i++){
            vis[i]=0;
            for(auto it:adj[i]){
                adjT[it].push_back(i);
            }
        }
        int scc=0;
        while(!st.empty()){
            int node=st.top();
            st.pop();

            if(!vis[node]){
                scc++;
                dfs3(node,vis,adjT);
            }
        }

        
    }
     
       

    //STORE ALL IN TIME ORDER
    void dfs(int i,vector<bool>&vis,vector<vector<int>>& adj,stack<int>& st){
        vis[i]=true;
        for(auto node:adj[i]){
            if(!vis[node]){
                dfs(node,vis,adj,st);
            }
        }
        st.push(i);
    }

    //step3
    void dfs3(int i,vector<bool>&vis,vector<vector<int>>& adjT){
        vis[i]=true;
        for(auto node:adjT[i]){
            if(!vis[node]){
                dfs3(node,vis,adjT);
            }
        }
        
    }

     

};


//leet
class Solution {
public:
    vector<string> maxNumOfSubstrings(string s) {
        int n = s.size();
        vector<int> first(26, n), last(26, -1);
        // 1. Find [first, last] span for each character present in s
        for (int i = 0; i < n; i++) {
            int c = s[i] - 'a';
            first[c] = min(first[c], i);
            last[c] = max(last[c], i);
        }
        // 2. Build directed graph (26 nodes): u -> v if v appears inside [first[u], last[u]]
        vector<vector<int>> adj(26);
        for (int u = 0; u < 26; u++) {
            if (last[u] == -1) continue;
            vector<bool> added(26, false);
            for (int i = first[u]; i <= last[u]; i++) {
                int v = s[i] - 'a';
                if (v != u && !added[v]) {
                    adj[u].push_back(v);
                    added[v] = true;
                }
            }
        }
        // 3. Kosaraju Step 1: DFS on adj to record finish order
        vector<bool> vis(26, false);
        stack<int> st;
        for (int i = 0; i < 26; i++) {
            if (last[i] != -1 && !vis[i]) {
                dfs1(i, vis, adj, st);
            }
        }
        // 4. Kosaraju Step 2: Reverse the graph
        vector<vector<int>> adjT(26);
        for (int u = 0; u < 26; u++) {
            vis[u] = false;
            for (int v : adj[u]) {
                adjT[v].push_back(u);
            }
        }
        // 5. Kosaraju Step 3: DFS on adjT to group nodes into SCCs
        vector<int> comp(26, -1);
        vector<vector<int>> sccs;
        while (!st.empty()) {
            int node = st.top();
            st.pop();
            if (!vis[node]) {
                int id = sccs.size();
                sccs.push_back({});
                dfs3(node, id, vis, adjT, comp, sccs[id]);
            }
        }
        // 6. Every sink SCC (out-degree 0 in the condensation DAG) is a minimal valid substring
        vector<string> ans;
        for (int id = 0; id < (int)sccs.size(); id++) {
            bool isSink = true;
            int L = n, R = -1;
            for (int u : sccs[id]) {
                L = min(L, first[u]);
                R = max(R, last[u]);
                for (int v : adj[u]) {
                    if (comp[v] != id) {
                        isSink = false;
                        break;
                    }
                }
                if (!isSink) break;
            }
            if (isSink) {
                ans.push_back(s.substr(L, R - L + 1));
            }
        }
        return ans;
    }
    void dfs1(int i, vector<bool>& vis, const vector<vector<int>>& adj, stack<int>& st) {
        vis[i] = true;
        for (int node : adj[i]) {
            if (!vis[node]) {
                dfs1(node, vis, adj, st);
            }
        }
        st.push(i);
    }
    void dfs3(int i, int id, vector<bool>& vis, const vector<vector<int>>& adjT,
              vector<int>& comp, vector<int>& nodes) {
        vis[i] = true;
        comp[i] = id;
        nodes.push_back(i);
        for (int node : adjT[i]) {
            if (!vis[node]) {
                dfs3(node, id, vis, adjT, comp, nodes);
            }
        }
    }
};