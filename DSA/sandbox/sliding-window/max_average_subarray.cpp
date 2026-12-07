
// Sliding Window alogrithm.
// Maximum Average Subarray I
// You are given an integer array nums consisting of n elements, and an integer k. 
// Find a contiguous subarray whose length is equal to k that has the maximum average value and return this value.
// Input: nums = [1, 12, -5, -6, 50, 3], k = 4
// Output: 12.75

#include<iostream>
#include<vector>



// sliding window algorithm - O(n)
double maximum_average_subarray_I(std::vector<int> &nums, int k){
    size_t n = nums.size();
    if(k <= 0 || k > n){
        return -1.0;
    }
    
    double current_average = 0.0;
    double total = 0.0;

    // 1st step: store the initial sum/product in a collection
    for(int i = 0; i<k; i++){
        total  += nums[i];
        current_average = total/k;
    }
    double max_average = current_average;

    // 2nd step: do the actual sliding window with a) romove trail b) add leading
    for(int i = 0; i < n - k; i++){
        total -= nums[i];
        total += nums[i+k];
        current_average = total/k;
        // 3rd step: Do the business here
        if(current_average > max_average){
            max_average = current_average;
        }
    }
    // return the solution    
    return max_average;
}

int main(){
    std::vector<int> A{1, 12, -5, -6, 50, 3};
    int k = 4;
    std::cout << "Max average of subarray size " << k << ": " << maximum_average_subarray_I(A, k) << std::endl;
   

}
