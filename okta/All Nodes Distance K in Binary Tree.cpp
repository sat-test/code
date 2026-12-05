/*
Given the root of a binary tree, the value of a target node target, and an integer k, return an array of the values of all nodes that have a distance k from the target node.

You can return the answer in any order.

Example 1:

Input: root = [3,5,1,6,2,0,8,null,null,7,4], target = 5, k = 2
Output: [7,4,1]
Explanation: The nodes that are a distance 2 from the target node (with value 5) have values 7, 4, and 1.
Example 2:

Input: root = [1], target = 1, k = 3
Output: []
*/

/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode(int x) : val(x), left(NULL), right(NULL) {}
 * };
 */
class Solution {
private:
    void findNodesAtDistance(TreeNode *curr, int dist, int k, vector<int> &res) {
        if(curr == nullptr) {
            return;
        }
        if(dist == k) {
            res.push_back(curr-> val);
            return;
        }
        findNodesAtDistance(curr-> left, dist+1, k, res);
        findNodesAtDistance(curr-> right, dist+1, k, res);
    }
    int solve(TreeNode *curr, TreeNode *target, int k, vector<int> &res) {
        if(curr == nullptr) {
            return -1;
        }
        if(curr == target) {
            findNodesAtDistance(curr, 0, k, res);
            return 1;
        }
        int leftDistance = solve(curr-> left, target, k, res);
        if(leftDistance != -1) {
            if(leftDistance == k) {
                res.push_back(curr-> val);
            } else {
                findNodesAtDistance(curr-> right, leftDistance + 1, k, res);
            }
            return leftDistance + 1;
        } 
        int rightDistance = solve(curr-> right, target, k, res);
        if(rightDistance != -1) {
            if(rightDistance == k) {
                res.push_back(curr-> val);
            } else {
                findNodesAtDistance(curr-> left, rightDistance+1, k, res);
            }
            return rightDistance + 1;
        }
        return -1;
    }
public:
    vector<int> distanceK(TreeNode* root, TreeNode* target, int k) {
        vector<int> res;
        solve(root, target, k, res);
        return res;
    }
};
