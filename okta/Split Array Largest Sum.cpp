/*
Given an integer array nums and an integer k, split nums into k non-empty subarrays such that the largest sum of any subarray is minimized.

Return the minimized largest sum of the split.

A subarray is a contiguous part of the array.

Example 1:

Input: nums = [7,2,5,10,8], k = 2
Output: 18
Explanation: There are four ways to split nums into two subarrays.
The best way is to split it into [7,2,5] and [10,8], where the largest sum among the two subarrays is only 18.
Example 2:

Input: nums = [1,2,3,4,5], k = 2
Output: 9
Explanation: There are four ways to split nums into two subarrays.
The best way is to split it into [1,2,3] and [4,5], where the largest sum among the two subarrays is only 9.

*/

class Solution {
private:
    bool canSplit(vector<int> &nums, int maxSum, int k) {
        int cnt = 1;
        int sum = 0;
        for(int num : nums) {
            if((sum+num) > maxSum) {
                ++cnt;
                sum = num;
            } else {
                sum += num;
            }
        }
        return cnt <= k;
    }
public:
    int splitArray(vector<int>& nums, int k) {
        int n = nums.size();
        if(n < k) {
            return 0;
        }
        int low = INT_MIN, high = 0, mid;
        for(int num : nums) {
            high += num;
            low = max(low, num);
        }
        
        while(low <= high) {
            mid = low + (high - low) / 2;
            if(canSplit(nums, mid, k)) {
                high = mid-1;
            } else {
                low = mid+1;
            }
        }
        return low;
    }
};
