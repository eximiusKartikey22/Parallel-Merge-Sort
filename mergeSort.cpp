#include "mergeSort.hpp"
#include <vector>

void recursiveSort(std::vector<int>& nums, int left, int right) {
    if (left >= right) {
        return;
    }
    int mid = left + (right - left) / 2;

    recursiveSort(nums, left, mid);
    recursiveSort(nums, mid + 1, right);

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

void mergeSort(std::vector<int>& nums) {
    if (nums.size() == 0) return;
    recursiveSort(nums, 0, nums.size() - 1);
}