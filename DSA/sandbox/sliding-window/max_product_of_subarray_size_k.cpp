
// Sliding Window alogrithm.
// Maximum product of a kth subarray

#include<iostream>
#include<vector>
#include<numeric>
#include <functional>
#include <climits>
#include <algorithm>

// the solution for maximum product of subarray size k is same as maxiumum sum of subarray size k. we can solve it in two ways. 


// Naive sliding window - O(nk)
int max_subarray_product_size_k_O_nk(std::vector<int> &nums, int k){
    size_t n = nums.size();
    if(k <= 0 || k > n){
        return -1;
    }
    int max_product = INT_MIN;
    // Real sliding/work
    for(int i = 0; i<n - k + 1; i++){
        int current_product = std::accumulate(nums.begin()+i, nums.begin()+ i + k, 1, std::multiplies<int>());
        if(current_product > max_product){
            max_product = current_product;
        }
    }
    return max_product;
}




// Perfectly optimized sliding window solution - O(n)
int max_subarray_product_size_k(std::vector<int>& nums, int k){
    size_t n = nums.size();
    if(k <= 0 || k > n){
        return -1;
    }
    int max_product = INT_MIN;
    int current_product = 1;
    for(int i = 0; i < k; i++){
        current_product *= nums[i];
    }

    // real sliding/work
    for(int i = 0; i < n-k; i++){
        current_product /= nums[i];
        current_product *= nums[i+k];
        if(current_product > max_product){
            max_product = current_product;
        }
    }
    return max_product;
}


int main(){
    std::vector<int> A{4, 2, 1, -9, 8, 2, 3};
    int k = 4;
    std::cout << "Max Sum of subarray size " << k << ": " << max_subarray_product_size_k(A, k) << std::endl;
    std::cout << "Max Sum of subarray size " << k << ": " << max_subarray_product_size_k_O_nk(A, k) << std::endl;

}
