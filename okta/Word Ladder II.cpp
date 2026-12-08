/*
A transformation sequence from word beginWord to word endWord using a dictionary wordList is a sequence of words beginWord -> s1 -> s2 -> ... -> sk such that:

Every adjacent pair of words differs by a single letter.
Every si for 1 <= i <= k is in wordList. Note that beginWord does not need to be in wordList.
sk == endWord
Given two words, beginWord and endWord, and a dictionary wordList, return all the shortest transformation sequences from beginWord to endWord, or an empty list if no such sequence exists. Each sequence should be returned as a list of the words [beginWord, s1, s2, ..., sk].

Example 1:

Input: beginWord = "hit", endWord = "cog", wordList = ["hot","dot","dog","lot","log","cog"]
Output: [["hit","hot","dot","dog","cog"],["hit","hot","lot","log","cog"]]
Explanation: There are 2 shortest transformation sequences:
"hit" -> "hot" -> "dot" -> "dog" -> "cog"
"hit" -> "hot" -> "lot" -> "log" -> "cog"
Example 2:

Input: beginWord = "hit", endWord = "cog", wordList = ["hot","dot","dog","lot","log"]
Output: []
Explanation: The endWord "cog" is not in wordList, therefore there is no valid transformation sequence.

*/

class Solution {
private:
    int inf = 505;
    void dfs(unordered_map<string, vector<string>> &adj, string beginWord, string endWord, vector<vector<string>> &res, vector<string> curr) {
        if(beginWord == endWord) {
            reverse(curr.begin(), curr.end());
            res.push_back(curr);
            return;
        }
        for(auto it: adj[endWord]) {
            curr.push_back(it);
            dfs(adj, beginWord, it, res, curr);
            curr.pop_back();
        }
    }
public:
    vector<vector<string>> findLadders(string beginWord, string endWord, vector<string>& wordList) {
        vector<vector<string>> res;
        unordered_set<string> words;
        unordered_map<string, int> dist;
        for(auto it: wordList) {
            words.insert(it);
            dist[it] = inf;
        }
        if(!words.count(endWord)) {
            return res;
        }
        int d = 0;
        unordered_map<string, vector<string>> adj;
        queue<string> q;
        q.push(beginWord);
        dist[beginWord] = 0;
        while(!q.empty()) {
            int sz = q.size();
            bool isFound = false;
            while(sz--) {
                string word = q.front();
                q.pop();
                string parent = word;
                for(int i=0; i<word.size(); i++) {
                    char temp = word[i];
                    for(char ch='a'; ch <='z'; ch++) {
                        word[i] = ch;
                        if(words.count(word)) {
                            if(dist[word] == inf) {
                                dist[word] = d+1;
                                q.push(word);
                            }
                            if(dist[word] == d+1) {
                                adj[word].push_back(parent);
                            }
                            if(word == endWord) {
                                isFound = true;
                            }
                        }
                    }
                    word[i] = temp;
                }
            }
            if(isFound) {
                break;
            }
            ++d;
        }
        vector<string> curr;
        curr.push_back(endWord);
        dfs(adj, beginWord, endWord, res, curr);
        return res;
    }
};
