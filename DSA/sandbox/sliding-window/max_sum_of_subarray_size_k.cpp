
// Sliding Window alogrithm.
// In this part, we will use sliding window pattern algorithm to solve some various types of problems. 
// A sliding window algorithm is a kind of algorithm which we select a window and we slide it accordingly to left or right to solve a problem. 





// Maximum sum of a kth subarray
// In here, we will use sliding window to solve this problem. 

#include<iostream>
#include<vector>
#include<numeric>
#include<climits>



// This is a solution for the problem and is sliding window algorithm, but it is O(nk) in time complexity, becuase we do k addition operation on each sliding. 
int max_subarray_sum_size_k_O_nk(std::vector<int> &nums, int k){
    size_t n = nums.size();
    if(k > n){
        return -1;
    }
    int max_sum = INT_MIN;
    for(int i = 0; i<n - k + 1; i++){
        int current_sum = std::accumulate(nums.begin() + i, nums.begin() + i + k, 0);
        if(current_sum > max_sum){
            max_sum = current_sum;
        }
    }
    return max_sum;
}




// This function is the perfect optimized solution for this problem using sliding window. in here, we only do 2 addition operation in sliding. 
// O(n) of time and O(1) of space
int max_subarray_sum_size_k(std::vector<int>& nums, int k){
    size_t n = nums.size();
    if(k > n){
        return -1;
    }
    int max_sum = INT_MIN;   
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
    std::cout << "Max Sum of subarray size " << k << ": " << max_subarray_sum_size_k_O_nk(A, k) << std::endl;

}