#include<iostream>
#include<vector>
#include<queue>
using namespace std;


// minimum number of steps to get to start and the end from the given number of array 
//we apply dijkstra to get the minimum number 
// the number of nodes are from 0 to mod-1 cause that is gone be the domain 


class Solution {
  public:
    int minSteps(vector<int>& arr, int start, int end) {
        // code here
        
        if(start==end)return 0;
        vector<int> dist(1000,1e9);
        queue<pair<int,int>>q;
        int mod=1000;
        q.push({start,0});
        
        while(!q.empty()){
            auto [node,step]=q.front();
            q.pop();
            
            for(auto it:arr){
                int num=(node*it)%mod;
                if(step+1<dist[num]){
                    dist[num]=step+1;
                    if(num==end)return step+1;
                    q.push({num,step+1});
                }
            }
        }
        
        return -1;//if we cannot get it 
    }
};