#include<iostream>
#include<vector>
using namespace std;

class Solution {
  public:
    void floydWarshall(vector<vector<int>> &dist) {
        // Code here
        int v=dist.size();
        
        
        for(int via=0;via<v;via++){
            for(int i=0;i<v;i++){
                if(dist[i][via]==1e8)continue;// this is important to skip becaus esomthinf of 1e8-1 looks walid buts it not 
                for(int j=0;j<v;j++){
                    if(dist[via][j]==1e8)continue;
                    dist[i][j]=min(dist[i][j],dist[i][via]+dist[via][j]);
                }
            }
        }
        
        //for negative cycle
        // for(int i=0;i<v;i++){
        //     if(dist[i][j]<0){
        //         //
        //     }
        // }
        
         
        
        
    }
};