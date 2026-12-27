#include<iostream>
#include<vector>
using namespace std;

class Solution {
private:
    int timer=0;
private:
    void dfs(int node,int parent,vector<bool>&vis,vector<vector<int>>& adj,vector<int>&tin,
                vector<int>&low,vector<vector<int>>& bridges){
        
        vis[node]=true;
        tin[node]=low[node]=timer;
        timer++;

        for(auto it:adj[node]){
            if(it==parent)continue;
            if(vis[it]==false){
                dfs(it,node,vis,adj,tin,low,bridges);
                low[node]=min(low[node],low[it]);

                //bridges
                if(low[it] > tin[node]){
                    bridges.push_back({node,it});
                }
            }

            else{
                low[node]=min(low[node],low[it]);
            }
        }
    }
public:
    vector<vector<int>> criticalConnections(int n, vector<vector<int>>& connections) {
        vector<bool> vis(n,false);
        vector<vector<int>> adj(n);

        for(const auto& it : connections) {
            adj[it[0]].push_back(it[1]);
            adj[it[1]].push_back(it[0]);
        }

        vector<int>tin(n);
        vector<int>low(n);

        vector<vector<int>> bridges;
        dfs(0,-1,vis,adj,tin,low,bridges);
        return bridges;
    }
};