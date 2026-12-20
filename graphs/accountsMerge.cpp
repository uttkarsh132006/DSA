#include<iostream>
#include<vector>
#include<map>
using namespace std;

class MyDSU {
    // define your DSU
    vector<int>rank,parent,size;
    
  public:
    MyDSU(int n) {
        // code here
        rank.resize(n,0);
        parent.resize(n);
        size.resize(n,1);
        for(int i=0;i<n;i++){
            parent[i]=i;
        }
    }

    int find(int x) {
        
        // code here
        if(x==parent[x])return x;
        return parent[x]=find(parent[x]);
    }

        
    void unionSet(int x, int y) {
        // code here
        
        int ulp_x=find(x);
        int ulp_y=find(y);
        if(ulp_x==ulp_y)return;
        
        if(rank[ulp_x]<rank[ulp_y]){
            parent[ulp_x]=ulp_y;
        }
        else if(rank[ulp_x]>rank[ulp_y]){
            parent[ulp_y]=ulp_x;
        }
        else{
            parent[ulp_y]=ulp_x;
            rank[ulp_x]++;
        }
    }
    //union by size
    void unionBySize(int u, int v) {
        int ulp_u = find(u) ;
        int ulp_v = find(v);
        if (ulp_u == ulp_v)
            return;
        if (size[ulp_u] < size[ulp_v]) {
            parent [ulp_u] = ulp_v;
            size[ulp_v] += size[ulp_u];
        }
        else {
            parent [ulp_v] = ulp_u;
            size[ulp_u] += size[ulp_v];
        }
    }   
};


class Solution {
public:
    vector<vector<string>> accountsMerge(vector<vector<string>>& accounts) {
        int n=accounts.size();
        unordered_map<string,int> mapMail;
        MyDSU ds(n);
        for(int i=0;i<n;i++){
            for(int j=1;j<accounts[i].size();j++){
                string mail=accounts[i][j];
                if(mapMail.find(mail)!=mapMail.end()){
                    mapMail[mail]=i;
                }
                else{
                    ds.unionBySize(i,mapMail[mail]);
                }
            }
        }

        vector<vector<string>> mergeMail(n);
        for(auto it:mapMail){
            string mail=it.first;
            int node=ds.find(it.second);

            mergeMail[node].push_back(mail);
        }

        vector<vector<string>> ans;

        for(int i=0;i<n;i++){
            if(mergeMail[i].empty())continue;
            sort(mergeMail[i].begin(),mergeMail[i].end());
            vector<string> temp;
            temp.push_back(accounts[i][0]);
            for(auto it:mergeMail[i]){
                temp.push_back(it);
            }
            ans.push_back(temp);
        }

        return ans;
    }
};