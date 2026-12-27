#include<iostream>
#include<vector>
using namespace std;

class Solution {
private:
    int timer=0;
private:
    void dfs(int i,int parent,vector<bool>& vis,vector<vector<int>>&adj,
            vector<int>&tim ,vector<int>&low,vector<bool>&mark){
        
        vis[i]=true;
        low[i]=tim[i]=timer;
        timer++;
        
        int child=0;
        for(auto it:adj[i]){
            if(it==parent)continue;
            
            if(!vis[it]){
                dfs(it,i,vis,adj,tim,low,mark);
                low[i]=min(low[i],low[it]);
                
                if(parent!=-1&&low[it]>=tim[i]){
                    mark[i]=true;
                }
                child++;
            }
            else{
                low[i]=min(low[i],tim[it]);
            }
        }
        
        if(child>1&&parent==-1){
            mark[i]=true;
        }
    }
  public:
    vector<int> articulationPoints(int V, vector<vector<int>>& edges) {
        vector<vector<int>> adj(V);
        for(const auto & it:edges){
            adj[it[0]].push_back(it[1]);
            adj[it[1]].push_back(it[0]);
        }
        
        vector<int> tim(V),low(V);
        vector<bool> mark(V,false),vis(V,false);
        
        for(int i=0;i<V;i++){
            if(!vis[i]){
                dfs(i,-1,vis,adj,tim,low,mark);
                
            }
        }
        
        vector<int>ans;
        for(int i=0;i<V;i++){
            if(mark[i]){
                ans.push_back(i);
            }
        }
        
        if(ans.size()==0)return {-1};
        
        return ans;
        
    }
};