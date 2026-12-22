#include<iostream>
#include<vector>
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

class Solution{
    int dr[4]={-1,0,0,1};
    int dc[4]={0,-1,1,0};
public:
vector<int> numOfIslands(int n, int m, vector<vector<int>> &A){
        int k=A.size();

        vector<vector<int>> graph(n,vector<int>(m,0));
        MyDSU ds(m*n);

        vector<vector<bool>> vis(n,vector<bool>(m,false));

        int cnt=0;
        vector<int> ans;

        for(const auto& it:A){
            int row=it[0];
            int colm=it[1];

            if(vis[row][colm]){ 
                ans.push_back(cnt);
                continue;
            }

            vis[row][colm]=true;
            cnt++; 

            for(int i=0;i<4;i++){
                int adjr=row+dr[i];
                int adjc=colm+dc[i];

                if(adjr>=0&&adjr<n&&adjc>=0&&adjc<m){
                    if(vis[adjr][adjc]){
                        int nodeNo=row*m+colm; //finding the inddex in a 2d array 
                        int adjNo=adjr*m+adjc;
                        if(ds.find(nodeNo)!=ds.find(adjNo)){ //if not connected
                            cnt--;
                            ds.unionBySize(nodeNo,adjNo);
                        }
                    }
                }
            }
            ans.push_back(cnt);
        }

        return ans;

    }
};