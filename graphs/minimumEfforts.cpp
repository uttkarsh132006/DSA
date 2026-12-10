#include<iostream>
#include<vector>
#include<queue>
using namespace std;

class Solution {
    int dr[4]={-1,0,0,1};
    int dc[4]={0,-1,1,0};
public:
    int minimumEffortPath(vector<vector<int>>& heights) {
        int m=heights.size();
        int n=heights[0].size();

        vector<vector<int>> dist(m,vector<int>(n,1e9));

        dist[0][0]=0;

        priority_queue<
            pair<int,pair<int,int>>,
            vector<pair<int,pair<int,int>>>,
            greater<pair<int,pair<int,int>>>
        > pq;

        pq.push({0,{0,0}});

        while(!pq.empty()){
            auto it=pq.top();
            pq.pop();
            int df=it.first;
            int row=it.second.first;
            int col=it.second.second;

            for(int d=0;d<4;d++){
                int r=row+dr[d];
                int c=col+dc[d];

                if(r>=0&&r<m&&c>=0&&c<n){
                    int diff=abs(heights[row][col]-heights[r][c]);
                    if(max(diff,df)<dist[r][c]){
                        dist[r][c]=max(diff,df);
                        pq.push({dist[r][c],{r,c}});
                    }


                }
            }

        }

        return dist[m-1][n-1];

    }
};


//the above soln is correct and passes 

//this is the soln claude wrote after rewiewing my code

class Solution {
    int dr[4] = {-1, 0, 0, 1};
    int dc[4] = {0, -1, 1, 0};
public:
    int minimumEffortPath(vector<vector<int>>& heights) {
        int m = heights.size();
        int n = heights[0].size();

        vector<vector<int>> dist(m, vector<int>(n, INT_MAX));
        dist[0][0] = 0;

        using T = tuple<int,int,int>;
        priority_queue<T, vector<T>, greater<T>> pq;
        pq.push({0, 0, 0});

        while (!pq.empty()) {
            auto [df, row, col] = pq.top();
            pq.pop();

            if (df > dist[row][col]) continue;//early skip
            if (row == m - 1 && col == n - 1) return df; //cause ones we pop out the the m-1 and n-1 it wont come again

            for (int d = 0; d < 4; d++) {
                int r = row + dr[d];
                int c = col + dc[d];

                if(r>=0&&r<m&&c>=0&&c<n){
                    int diff=abs(heights[row][col]-heights[r][c]);
                    if(max(diff,df)<dist[r][c]){
                        dist[r][c]=max(diff,df);
                        pq.push({dist[r][c],r,c});
                    }


                }
            }
        }
        return dist[m-1][n-1];
    }
};