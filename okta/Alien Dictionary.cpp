/*
An alien language uses the lowercase English alphabet, but the order of its letters is unknown. You are given an array of strings words[] that is claimed to be sorted lexicographically according to the rules of the alien language.

Determine the order of the letters in the alien alphabet.

If a valid ordering exists, return a string containing all unique letters in lexicographical order according to the alien language.
Otherwise, return an empty string.
If a string s1 is lexicographically smaller than a string s2, and the first position at which they differ contains letter a in s1 and letter b in s2, then a must appear before b in the alien alphabet.
If one word is a prefix of the other, the shorter word must appear before the longer word.

Note: The driver code prints true if the returned order is valid; otherwise, it prints false.

Examples:

Input: words[] = ["baa", "abcd", "abca", "cab", "cad"]
Output: true
Explanation: A possible correct order of letters in the alien dictionary is "bdac".
The pair "baa" and "abcd" suggests 'b' appears before 'a' in the alien dictionary.
The pair "abcd" and "abca" suggests 'd' appears before 'a' in the alien dictionary.
The pair "abca" and "cab" suggests 'a' appears before 'c' in the alien dictionary.
The pair "cab" and "cad" suggests 'b' appears before 'd' in the alien dictionary.
So, 'b' -> 'd' -> 'a' -> 'c' is a valid ordering.
Input: words[] = ["caa", "aaa", "aab"]
Output: true
Explanation: A possible correct order of letters in the alien dictionary is "cab".
The pair "caa" and "aaa" suggests 'c' appears before 'a'.
The pair "aaa" and "aab" suggests 'a' appear before 'b' in the alien dictionary. 
So, 'c' -> 'a' -> 'b' is a valid ordering.
Input: words[] = ["ab", "cd", "ef", "ad"]
Output: ""
Explanation: No valid ordering of letters is possible.
The pair "ab" and "ef" suggests "a" appears before "e".
The pair "ef" and "ad" suggests "e" appears before "a", which contradicts the ordering rules.

*/

class Solution {
  private: 
    vector<int> topoSort(vector<vector<int>> &adj, int V, vector<bool> &present) {
        vector<int> indegree(V, 0);
        for(int i=0; i<V; i++) {
            for(int j=0; j<adj[i].size(); j++) {
                ++indegree[adj[i][j]];
            }
        }
        queue<int> q;
        for(int i=0; i<V; i++) {
            if(present[i] && indegree[i] == 0) {
                q.push(i);
            }
        }
        vector<int> res;
        while(!q.empty()) {
            int u = q.front();
            q.pop();
            res.push_back(u);
            for(int i=0; i<adj[u].size(); i++) {
                --indegree[adj[u][i]];
                if(indegree[adj[u][i]] == 0) {
                    q.push(adj[u][i]);
                }
            }
        }
        return res;
    }
  public:
    string findOrder(vector<string> &words) {
        int n = words.size();
        vector<vector<int>> adj(26);
        vector<bool> present(26, false);
        
        for(auto word : words) {
            for(char ch : word) {
                present[ch-'a'] = true;
            }
        }
        
        for(int i=0; i<n-1; i++) {
            string word1 = words[i];
            string word2 = words[i+1];
            int N = min(word1.size(), word2.size());
            bool found = false;
            
            for(int j=0; j<N; j++) {
                if(word1[j] != word2[j]) {
                    adj[word1[j]-'a'].push_back(word2[j]-'a');
                    found = true;
                    break;
                }
            }
            
            if(!found && word1.size() > word2.size()) {
                return "";
            }
        }
        
        int unique = 0;
        for(int i=0; i<26; i++) {
            if(present[i]) {
                ++unique;
            }
        }
        
        vector<int> topoVec = topoSort(adj, 26, present);
        if(topoVec.size() != unique) {
            return "";
        }
        
        string res = "";
        for(auto it : topoVec) {
            res += (it + 'a');
        }
        
        return res;
    }
};
