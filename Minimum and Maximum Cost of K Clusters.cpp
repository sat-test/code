/*
The hard disk of a computer has n sectors, where the size stored in the i-th sector is denoted by sectorCost[i], for all 1 ≤ i ≤ n. The hard disk needs to be divided into exactly clusterCount clusters. A cluster division of a hard disk into clusterCount parts looks like this:

sectorCost[1..x₁], sectorCost[x₁ + 1 .. x₂], ..., sectorCost[x_(clusterCount−1) + 1 .. n].

The cost of cluster division into a part [x, ..., y] is defined as sectorCost[x] + sectorCost[y].

Find the minimum and the maximum possible costs of cluster division. Return an array of 2 elements where the first element represents the minimum possible cost of clustering and the second element represents the maximum possible cost of clustering.

Example

Given n = 5, sectorCost = [1, 2, 3, 2, 5] and clusterCount = 3.

Minimum Cost:
If the disk is clustered as [1], [2], [3, 2, 5].
Cost of partitioning = (sectorCost[1] + sectorCost[1]) + (sectorCost[2] + sectorCost[2]) + (sectorCost[3] + sectorCost[5]) = (1 + 1) + (2 + 2) + (3 + 5) = 14. (1-based indexing)

Maximum Cost:
If the disk is clustered as [1, 2, 3], [2], [5].
Cost of partitioning = (sectorCost[1] + sectorCost[3]) + (sectorCost[4] + sectorCost[4]) + (sectorCost[5] + sectorCost[5]) = (1 + 3) + (2 + 2) + (5 + 5) = 18. (1-based indexing)

Hence, return [14, 18].
*/

class Solution {
public:
    vector<long long> minMaxCost(vector<int>& sectorCost, int clusterCount) {
        int n = sectorCost.size();

        if (clusterCount == 1) {
            long long cost = (long long)sectorCost[0] + sectorCost[n-1];
            return {cost, cost};
        }

        vector<long long> adjSum;

        for (int i = 0; i < n-1; i++) {
            adjSum.push_back((long long)sectorCost[i] + sectorCost[i+1]);
        }

        sort(adjSum.begin(), adjSum.end());

        long long sideSum = (long long)sectorCost[0] + sectorCost[n-1];

        long long minCost = sideSum;
        long long maxCost = sideSum;

        for (int i = 0; i < clusterCount-1; i++) {
            minCost += adjSum[i];
            maxCost += adjSum[n-2-i];
        }

        return {minCost, maxCost};
    }
};

int main() {
    Solution sol;

    vector<pair<vector<int>, int>> tests = {
        {{1, 2, 3, 2, 5}, 3},
        {{1, 2, 3, 4, 5}, 1},
        {{1, 2, 3, 4, 5}, 5},
        {{5, 5, 5, 5}, 2},
        {{1, 100, 1, 100, 1}, 2},
        {{3, 9, 1, 2, 8, 4}, 3},
        {{10, 20}, 2},
        {{7}, 1},
        {{2, 2, 2, 2, 2}, 3},
        {{1000000000, 1000000000, 1000000000}, 2}
    };

    vector<vector<long long>> expected = {
        {14, 18},
        {6, 6},
        {30, 30},
        {20, 20},
        {103, 103}, 
        {20, 31},    
        {60, 60},    
        {14, 14},
        {12, 12},
        {4000000000LL, 4000000000LL}
    };

    for (int i = 0; i < tests.size(); i++) {
        auto arr = tests[i].first;
        int k = tests[i].second;

        auto result = sol.minMaxCost(arr, k);

        cout << "Test " << i + 1 << ": "
             << (result == expected[i] ? "PASS" : "FAIL")
             << " | Output: [" << result[0] << ", " << result[1] << "]"
             << " | Expected: [" << expected[i][0] << ", "
             << expected[i][1] << "]\n";
    }

    return 0;
}
