
// Sliding Window alogrithm.
// In this part, we will use sliding window pattern algorithm to solve some various types of problems. 
// A sliding window algorithm is a kind of algorithm which we select a window and we slide it accordingly to left or right to solve a problem. 





// Maximum sum of a kth subarray
// In here, we will use sliding window to solve this problem. 

#include<iostream>
#include<vector>




// This function is the perfect optimized solution for this problem using sliding window.
// O(n) of time and O(1) of space
int max_subarray_sum_size_k(std::vector<int>& nums, int k){
    size_t n = nums.size();
    if(k > n){
        return -1;
    }
    int max_sum = __WINT_MIN__; 
    int current_sum = 0;
    for(int i = 0; i<k; i++){
        current_sum += nums[i];
    }

    for(int i = 0; i < n - k; i++){
        current_sum -= nums[i];
        current_sum += nums[i + k];
        if(current_sum > max_sum){
            max_sum = current_sum;
        }
    }
    return max_sum;
}


int main(){
    std::vector<int> A{4, 2, 1, -9, 8, 4, 3};
    int k = 4;
    std::cout << "Max Sum of subarray size " << k << ": " << max_subarray_sum_size_k(A, k) << std::endl;

}