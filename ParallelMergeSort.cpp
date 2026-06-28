#include "parallelMergeSort.hpp"
#include <vector>
#include <thread>
#include <algorithm> // Required for std::sort fallback

void parallelRecursiveSort(std::vector<int>& nums, int left, int right) {
    const int THRESHOLD = 5000;

    // 1. Threshold Control: Fallback to sequential std::sort for small chunks
    if (right - left < THRESHOLD) {
        std::sort(nums.begin() + left, nums.begin() + right + 1);
        return;
    }

    if (left >= right) {
        return;
    }
    
    int mid = left + (right - left) / 2;

    // 2. Optimized Threading: Spawn ONE thread for the left half.
    std::thread left_thread([&nums, left, mid]() {
        parallelRecursiveSort(nums, left, mid);
    });

    // 3. Keep the CPU busy: Current parent thread sorts the right half.
    parallelRecursiveSort(nums, mid + 1, right);

    // 4. Wait for the left thread to finish before merging.
    left_thread.join();

    std::vector<int> result;
    int i = left;
    int j = mid + 1;

    while (i <= mid && j <= right) {
        if (nums[i] <= nums[j]) {
            result.push_back(nums[i]);
            i++;
        } else {
            result.push_back(nums[j]);
            j++;
        }
    }

    while (i <= mid) {
        result.push_back(nums[i]);
        i++;
    }

    while (j <= right) {
        result.push_back(nums[j]);
        j++;
    }

    for (int k = 0; k < result.size(); k++) {
        nums[left + k] = result[k];
    }
}

void parallelMergeSort(std::vector<int>& nums) {
    if (nums.size() == 0) return;
    parallelRecursiveSort(nums, 0, nums.size() - 1);
}