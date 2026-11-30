#include<vector>
#include<queue>
#include<unordered_set>
using namespace std;


//this is what i wrote after seeing the soln 

//ut the problem her is in the level traversing i change that curr and chage the abcd  and in the smsae 
//traversal if it founds another word it add it to curr also
class Solution {
public:
    vector<vector<string>> findLadders(string beginWord, string endWord, vector<string>& wordList) {
        vector<vector<string>> ans;
        queue<vector<string>>q;
        unordered_set<string>st(wordList.begin(),wordList.end());
        q.push({beginWord});
        
        while(!q.empty()){
            vector<string> del;
             int siz=q.size();
             for(int i=0;i<siz;i++){
                vector<string> curr=q.front();
                q.pop();
                string word=curr.back();
                if(word==endWord){
                    ans.push_back(curr);
                    continue;
                }
                for(int j=0;j<word.size();j++){
                    char m=word[j];
                    for(char c='a';c<='z';c++){
                        word[j]=c;
                        if(st.find(word)!=st.end()){
                            curr.push_back(word);
                            q.push(curr);
                            del.push_back(word);
                        }
                    }
                    word[j]=m;
                }
             }
             for(auto& c:del){
                st.erase(c);
             }


        }
        return ans;

    }
};


//correct & and it will give mle
class Solution {
public:
    vector<vector<string>> findLadders(string beginWord, string endWord, vector<string>& wordList) {
        vector<vector<string>> ans;
        queue<vector<string>>q;
        unordered_set<string>st(wordList.begin(),wordList.end());
        q.push({beginWord});
        
        while(!q.empty()){
            vector<string> del;
             int siz=q.size();
             for(int i=0;i<siz;i++){
                vector<string> curr=q.front();
                q.pop();
                string word=curr.back();
                if(word==endWord){
                    ans.push_back(curr);
                    continue;
                }
                for(int j=0;j<word.size();j++){
                    char m=word[j];
                    for(char c='a';c<='z';c++){
                        word[j]=c;
                        if(st.find(word)!=st.end()){
                            vector<string>next=curr;
                            next.push_back(word);
                            q.push(next);
                            del.push_back(word);
                        }
                    }
                    word[j]=m;
                }
             }
             for(auto& c:del){
                st.erase(c);
             }


        }
        return ans;

    }
};