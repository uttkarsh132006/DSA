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
    
    int sizeOFcont(int x){
        return size[x];
    }
};

class Solution {
    int dr[4]={-1,0,0,1};
    int dc[4]={0,-1,1,0};
public:
    int largestIsland(vector<vector<int>>& grid) {
        int m=grid.size();
        int n=grid[0].size();

         
        MyDSU ds(n*m);

        for(int i=0;i<m;i++){
            for(int j=0;j<n;j++){
                if(grid[i][j]==1){
                    
                    for(int d=0;d<4;d++){
                        int row=i+dr[d];
                        int col=j+dc[d];
                        if(row>=0&&row<m&&col>=0&&col<n){
                            if(grid[row][col]==1){
                                int node=i*n+j;
                                int adjN=row*n+col;
                                 
                                ds.unionBySize(node,adjN);//we do not have to check the ultimate parent becasue ist done by the union by size
                                    
                                
                            }
                        }
                    }
                }
            }
        }
        int ans=0;
        for(int row=0;row<m;row++){
            for(int col=0;col<n;col++){
                if(grid[row][col]==0){
                    int cnt=1;
                    vector<int>roots;
                    for(int d=0;d<4;d++){
                        int adjr=row+dr[d];
                        int adjc=col+dc[d];

                        if(adjr>=0&&adjr<m&&adjc>=0&&adjc<n){
                            
                            if(grid[adjr][adjc]==1){
                                 
                                int adjN = adjr*n+adjc;
                                int root=ds.find(adjN);
                                bool seen = false;
                                for(int r: roots){
                                    if(r==root){
                                        seen=true;
                                        break;
                                    }
                                    
                                }
                                if(!seen){  //seen->false;
                                    cnt+=ds.sizeOFcont(ds.find(adjN));
                                    roots.push_back(root);
                                }
                            }
                        }
                    }
                    ans=max(ans,cnt);
                }
            }
        }
        if(ans==0)return m*n;   //the case wheere no 0 are present;
        return ans;



    }
};