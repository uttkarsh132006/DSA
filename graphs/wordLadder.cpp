#include<vector>
#include<unordered_set>
#include <queue>
using namespace std;

//ye code maine lkha 
class Solution {
public:
    int ladderLength(string beginWord, string endWord, vector<string>& wordList){
         
        unordered_set<string>st(wordList.begin(),wordList.end());
         
        queue<pair<string,int>>q;

        q.push({beginWord,1});

        while(!q.empty()){
            string node=q.front().first;
            int cnt=q.front().second;
            string dup=node;
            q.pop();
            if(node==endWord){
                return cnt; //if found 
            }
            for(int i=0;i<node.size();i++){
                for(int j=0;j<26;j++){
                    node[i]=j+'a';
                    if(st.find(node)!=st.end()){
                        q.push({node,cnt+1});
                    }
                }
            }

            node=dup;

        }

        return -1; //if not found 



    }
};


//corect code
class Solution {

public:
    int ladderLength(string beginWord, string endWord, vector<string>& wordList){
         
        unordered_set<string>st(wordList.begin(),wordList.end());
         
        queue<pair<string,int>>q;

        q.push({beginWord,1});

        while(!q.empty()){
            string node=q.front().first;
            int cnt=q.front().second;
            string dup=node;
            q.pop();
            if(node==endWord){
                return cnt; //if found 
            }
            for(int i=0;i<node.size();i++){
                char orignal=node[i];
                for(char c='a';c<='z';c++){
                    node[i]=c;
                    if(st.find(node)!=st.end()){
                        q.push({node,cnt+1});
                        st.erase(node);
                    }
                }
                node[i]=orignal;

            }

             

        }

        return 0; //if not found 



    }
};
