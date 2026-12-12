#include<iostream>
#include<vector>

// Subarray target sum size k

int subarray_target_sum_size_k(const std::vector<int>& nums, int k, int target){
    int current_sum = 0;
    int n = static_cast<int>(nums.size());
    if(k <= 0 || k > n) return -1;
    for(int i = 0; i<k; i++){
        current_sum += nums[i];
    }
    int count = (current_sum == target) ? 1 : 0;
    for(int i = 0; i<n - k; i++){
        current_sum -= nums[i];
        current_sum += nums[i+k];
        if(current_sum == target){
            count++;
        }
    }
    return count;
}


int main()
{
    std::vector<int> A = {2, 3, 2, 2, 3, 1, 3, 8, 5, 0, 2, 4};
    int k = 3;
    std::cout << "Count: " << subarray_target_sum_size_k(A, k, 7) << std::endl;
    
    return 0;
}