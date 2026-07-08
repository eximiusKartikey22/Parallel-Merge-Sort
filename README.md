# Parallel Merge Sort Implementation

## Overview
- This project is a high-performance C++ implementation of the Merge Sort algorithm that leverages native multithreading to maximize multi-core CPU utilization. Rather than relying on standard sequential processing, this engine decomposes the sorting workload into concurrent threads while implementing strict depth-control mechanisms to prevent OS-level thread exhaustion.

- The architecture focuses heavily on system-level optimization, memory throughput, and efficient hardware utilization.

## Features

## Implementation Details
- **Native Multithreading**: Utilizes the C++ <thread> library to process array partitions concurrently, significantly reducing execution time on multi-core architectures.

- **Dynamic Thread Depth Control**: Implements a recursion threshold (5,000 elements). When subarrays fall below this size, the engine seamlessly falls back to a highly optimized sequential std::sort to prevent context-switching overhead and CPU thrashing.

- **Pass-by-Reference Memory Architecture**: Replaces traditional object-oriented pointer allocations with a functional pass-by-reference design, eliminating redundant heap allocations and reducing memory fragmentation.

- **Parallel Sorting**: Subarrays are sorted in parallel using multiple threads.

- **Merging**: Sorted subarrays are merged to produce the final sorted array.

## Performance Comparison
Benchmark tests were conducted using a dataset of 10,000,000 randomly generated integers on a local multi-core environment.
- Standard Merge Sort: ~3.02 seconds
- Parallel Merge Sort: ~0.45 seconds

Result: The parallel implementation achieved a **~6.7x** speedup, reducing total execution time by 85%.

## Getting Started

### Prerequisites
C++ Compiler: Must support C++11 and POSIX threads (e.g., MSYS2 UCRT64 GCC on Windows, or standard GCC/Clang on Linux/macOS).

### Installation
### Installation & Execution

1. **Clone the Repository:**

    ```bash
    git clone https://github.com/eximiusKartikey22/Parallel-Merge-Sort.git
    cd Parallel-Merge-Sort
    ```

2. **Compile the Code:**

    ```bash
    g++ -std=c++11 -O3 -pthread main.cpp mergeSort.cpp ParallelMergeSort.cpp -o parallel_sort
    ```

3. **Run the Benchmark:**

    * On Windows: .\parallel_sort.exe
    * On Linux/macOS: ./parallel_sort