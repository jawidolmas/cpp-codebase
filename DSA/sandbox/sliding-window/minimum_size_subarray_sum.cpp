
// Sliding Window alogrithm.
// Minimum Size Subarray Sum
// Given an array of positive integers nums and a positive integer target, return the minimal length of a 
// contiguous subarray of which the sum is greater than or equal to target.If there is no such subarray, return 0 instead.
// Input: target = 7, nums = [2, 3, 1, 2, 4, 3]
// Output: 2
// Explanation: The subarray [4, 3] has the minimal length (2) under the problem constraint.

#include<iostream>
#include<vector>

// As we have a nested loop, the while loop does constant work and it is O(n) int time and O(1) in space
int minimum_size_subarray_sum(const std::vector<int> &nums, int target){
    int i = 0;
    int window = __INT_MAX__;
    long long current_sum = 0;
    size_t n = nums.size();
    for(int j = 0; j<n; j++){
        current_sum += nums[j];
        while(current_sum >= target){
            window = std::min(window, (j-i+1));
            current_sum -= nums[i];
            i++;
        }
    }
    return window == __INT_MAX__ ? 0 : window;
}





int main(){
    std::vector<int> A{2, 3, 1, 2, 4, 3};
    int k = 7;
    std::cout << "Minimum size of subarray sum size  " << k << ": " << minimum_size_subarray_sum(A, k) << std::endl;
   

}
