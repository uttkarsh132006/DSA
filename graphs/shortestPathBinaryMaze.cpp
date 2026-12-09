#include<iostream>
#include<vector>
#include<queue>
using namespace std;


//optimal soln writen by me

//we do not nedd pq here because pq was need ed to the g the shortest at first but here its only +1 
//at every level so the q will suffice and it will cut hte extra logn time taken by the pq 
//which is good
class Solution {
    int dr[9]={-1,-1,-1,0,0,0,1,1,1};
    int dc[9]={-1,0,1,-1,0,1,-1,0,1};
public:
    int shortestPathBinaryMatrix(vector<vector<int>>& grid) {
        int n=grid.size();

         if(grid[0][0]!=0)return -1;    //edge case

        vector<vector<int>> dist(n,vector<int>(n,1e9));

        //priority_queue<tuple<int,int,int>,vector<tuple<int,int,int>>,greater<tuple<int,int,int>>>q;

        queue<tuple<int,int,int>> q;
        q.push({0,0,1});
         
        dist[0][0]=1;
        while(!q.empty()){
            auto [l,k,ds]=q.front();
            q.pop();

            for(int d=0;d<9;d++){
                int r=l+dr[d];
                int c=k+dc[d];

                if(r>=0&&r<n&&c>=0&&c<n&&grid[r][c]==0){
                    if(dist[r][c]>ds+1){
                        dist[r][c]=ds+1;
                        q.push({r,c,ds+1});

                    }
                }
            }


        }

         return dist[n-1][n-1]==1e9?-1:dist[n-1][n-1];


    }
};
