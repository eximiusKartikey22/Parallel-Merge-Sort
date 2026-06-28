#include <iostream>
#include <vector>
#include <chrono>
#include <cstdlib> // For rand()
#include "mergeSort.hpp"
#include "parallelMergeSort.hpp"

int main() {
    // Note: Kept at 10 million to match your 1e7 resume metric.
    const int SIZE = 10000000; 
    std::vector<int> nums(SIZE);
    
    std::cout << "Generating " << SIZE << " random numbers..." << std::endl;
    for (int i = 0; i < SIZE; ++i) {
        nums[i] = rand() % 10000000;
    }

    // Exact copy to ensure a fair benchmark
    std::vector<int> nums1 = nums;
    std::cout << "Data generation complete. Starting benchmark...\n" << std::endl;

    // --- Sequential Benchmark ---
    auto start = std::chrono::high_resolution_clock::now();
    mergeSort(nums);
    auto end = std::chrono::high_resolution_clock::now();
    
    std::chrono::duration<double> seqDuration = end - start;
    std::cout << "Sequential MergeSort time: " << seqDuration.count() << " seconds" << std::endl;

    // --- Parallel Benchmark ---
    start = std::chrono::high_resolution_clock::now();
    parallelMergeSort(nums1);
    end = std::chrono::high_resolution_clock::now();

    std::chrono::duration<double> parDuration = end - start;
    std::cout << "Parallel MergeSort time:   " << parDuration.count() << " seconds" << std::endl;

    return 0;
}