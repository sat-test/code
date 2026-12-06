/*
Given a 2D matrix matrix, handle multiple queries of the following type:

Calculate the sum of the elements of matrix inside the rectangle defined by its upper left corner (row1, col1) and lower right corner (row2, col2).
Implement the NumMatrix class:

NumMatrix(int[][] matrix) Initializes the object with the integer matrix matrix.
int sumRegion(int row1, int col1, int row2, int col2) Returns the sum of the elements of matrix inside the rectangle defined by its upper left corner (row1, col1) and lower right corner (row2, col2).
You must design an algorithm where sumRegion works on O(1) time complexity. 

Example 1:

Input
["NumMatrix", "sumRegion", "sumRegion", "sumRegion"]
[[[[3, 0, 1, 4, 2], [5, 6, 3, 2, 1], [1, 2, 0, 1, 5], [4, 1, 0, 1, 7], [1, 0, 3, 0, 5]]], [2, 1, 4, 3], [1, 1, 2, 2], [1, 2, 2, 4]]
Output
[null, 8, 11, 12]

Explanation
NumMatrix numMatrix = new NumMatrix([[3, 0, 1, 4, 2], [5, 6, 3, 2, 1], [1, 2, 0, 1, 5], [4, 1, 0, 1, 7], [1, 0, 3, 0, 5]]);
numMatrix.sumRegion(2, 1, 4, 3); // return 8 (i.e sum of the red rectangle)
numMatrix.sumRegion(1, 1, 2, 2); // return 11 (i.e sum of the green rectangle)
numMatrix.sumRegion(1, 2, 2, 4); // return 12 (i.e sum of the blue rectangle)
*/

class NumMatrix {
private:
    vector<vector<int>> dp;
public:
    NumMatrix(vector<vector<int>>& matrix) {
        int n = matrix.size();
        int m = matrix[0].size();
        dp = vector<vector<int>>(n, vector<int>(m, 0));
        dp[0][0] = matrix[0][0];

        for(int i=1; i<n; i++)  dp[i][0] = dp[i-1][0] + matrix[i][0];
        for(int j=1; j<m; j++)  dp[0][j] = dp[0][j-1] + matrix[0][j];

        for(int i=1; i<n; i++) {
            for(int j=1; j<m; j++) {
                dp[i][j] = (dp[i][j-1] + dp[i-1][j] - dp[i-1][j-1]) + matrix[i][j];
            }
        }
    }
    
    int sumRegion(int row1, int col1, int row2, int col2) {
        int topLeft = 0, topRight = 0, bottomLeft = 0, bottomRight = 0;
        if(row1 > 0)    topRight = dp[row1-1][col2];
        if(col1 > 0)    bottomLeft = dp[row2][col1-1];
        if(row1 > 0 && col1 > 0)    topLeft = dp[row1-1][col1-1];
        bottomRight = dp[row2][col2];
        return bottomRight - (topRight + bottomLeft - topLeft);
    }
};
