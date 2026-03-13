/*******************************************************************************
 * PROBLEM 61: Kth Largest Element in an Array
 *
 * CORE INSIGHT:
 * Two fundamentally different approaches exist:
 * 1. MIN-HEAP of size K: The smallest element in the heap IS the Kth largest
 *    overall, because K-1 larger elements sit above it.
 * 2. QUICKSELECT: Partition array around pivot; recurse only into the half
 *    containing the Kth position. Expected linear time.
 *
 * UNDER THE HOOD - Heap Array Layout:
 * A binary heap is a COMPLETE binary tree stored in a contiguous array.
 * For 0-indexed array:
 *   - Parent of node i:      (i - 1) / 2
 *   - Left child of node i:  2*i + 1
 *   - Right child of node i: 2*i + 2
 *
 * The heap property: Every parent <= children (min-heap) or >= children (max-heap).
 * This guarantees root is always min/max.
 *
 * WHY PUSH IS O(log N):
 * - Insert at end of array (next available slot in complete tree)
 * - "Bubble up": Compare with parent, swap if violates heap property
 * - Maximum swaps = tree height = floor(log2(N))
 * - Each swap is O(1) pointer arithmetic
 *
 * WHY POP IS O(log N):
 * - Swap root with last element
 * - Remove last element (now the old root)
 * - "Bubble down" (heapify): Compare new root with children, swap with
 *   smaller child (min-heap) or larger child (max-heap)
 * - Maximum swaps = tree height = floor(log2(N))
 *
 * HEAPIFY MECHANICS:
 * To convert arbitrary array to heap in O(N):
 * - Start from last non-leaf node: index (N/2 - 1)
 * - For each node down to 0, bubble down
 * - Why O(N) not O(N log N)? Nodes at bottom have short paths. Mathematical
 *   sum: sum of (nodes at height h) * h converges to O(N).
 *
 * WHY MIN-HEAP FOR KTH LARGEST:
 * - Maintain exactly K elements
 * - Min-heap root = smallest of those K elements
 * - That smallest of K largest = Kth largest overall
 * - Using max-heap would require keeping all N elements
 *
 * QUICKSELECT VS HEAP:
 * - Quickselect: O(N) average, O(N^2) worst. In-place. No extra space.
 * - Min-heap K: O(N log K). Guaranteed. Uses O(K) space.
 * - If K << N, heap approach has better worst-case.
 * - If K ~ N, quickselect wins on average.
 *
 * COMPLEXITY:
 * - Min-heap: Time O(N log K), Space O(K)
 * - Quickselect: Time O(N) average, O(N^2) worst. Space O(log N) stack.
 *
 ******************************************************************************/

#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <algorithm>

// Min-heap approach O(N log K)
int findKthLargestHeap(std::vector<int>& nums, int k) {
    // std::greater<int> makes priority_queue a MIN-heap
    // Default is std::less<int> which gives MAX-heap
    std::priority_queue<int, std::vector<int>, std::greater<int>> minHeap;

    std::cout << "\n=== MIN-HEAP APPROACH ===\n";
    std::cout << "Maintain heap of size K (smallest of K largest)\n\n";

    for (int num : nums) {
        std::cout << "Process " << num << ": ";
        minHeap.push(num);

        if (static_cast<int>(minHeap.size()) > k) {
            std::cout << "heap size > k, pop " << minHeap.top();
            minHeap.pop();
        }

        // Show heap
        std::priority_queue<int, std::vector<int>, std::greater<int>> temp = minHeap;
        std::cout << " | Heap: [";
        std::vector<int> v;
        while (!temp.empty()) {
            v.push_back(temp.top());
            temp.pop();
        }
        for (size_t i = 0; i < v.size(); ++i) {
            if (i > 0) std::cout << ", ";
            std::cout << v[i];
        }
        std::cout << "]\n";
    }

    return minHeap.top();
}

// Quickselect approach O(N) average
int partition(std::vector<int>& nums, int left, int right) {
    // Lomuto partition: pivot is rightmost element
    // Elements >= pivot go to left side (for finding kth largest in descending order)
    int pivot = nums[right];
    int i = left;

    std::cout << "  Pivot: " << pivot << "\n";

    for (int j = left; j < right; ++j) {
        if (nums[j] >= pivot) {  // For kth largest, partition descending
            std::swap(nums[i], nums[j]);
            i++;
        }
    }
    std::swap(nums[i], nums[right]);

    std::cout << "  After partition: [";
    for (size_t k = 0; k < nums.size(); ++k) {
        if (k > 0) std::cout << ", ";
        if (static_cast<int>(k) == i) std::cout << "(" << nums[k] << ")";
        else std::cout << nums[k];
    }
    std::cout << "]\n";
    std::cout << "  Pivot at index " << i << "\n";

    return i;
}

int quickselect(std::vector<int>& nums, int left, int right, int k) {
    if (left == right) return nums[left];

    std::cout << "\nQuickselect [" << left << ".." << right << "], finding index " << k-1 << ":\n";

    int pivotIndex = partition(nums, left, right);

    // pivotIndex elements are in their final sorted position (descending)
    // So if pivotIndex == k-1, we found the kth largest
    if (pivotIndex == k - 1) {
        std::cout << "  Found! Kth largest is " << nums[pivotIndex] << "\n";
        return nums[pivotIndex];
    } else if (pivotIndex > k - 1) {
        std::cout << "  Go left\n";
        return quickselect(nums, left, pivotIndex - 1, k);
    } else {
        std::cout << "  Go right\n";
        return quickselect(nums, pivotIndex + 1, right, k);
    }
}

int findKthLargestQuickselect(std::vector<int>& nums, int k) {
    std::cout << "\n=== QUICKSELECT APPROACH ===\n";
    std::cout << "Average O(N), partition around pivot\n";

    return quickselect(nums, 0, nums.size() - 1, k);
}

int main(int argc, char* argv[]) {
    if (argc < 2) { std::cerr << "Usage: " << argv[0] << " <input>\n"; return 1; }

    std::ifstream fin(argv[1]);
    int n, k;
    fin >> n >> k;
    std::vector<int> nums(n);
    for (int i = 0; i < n; ++i) fin >> nums[i];

    std::cout << "=== KTH LARGEST ELEMENT ===\n";
    std::cout << "Array: [";
    for (int i = 0; i < n; ++i) std::cout << (i > 0 ? ", " : "") << nums[i];
    std::cout << "]\n";
    std::cout << "K = " << k << "\n";

    std::vector<int> copy = nums;

    int result1 = findKthLargestHeap(nums, k);
    int result2 = findKthLargestQuickselect(copy, k);

    std::cout << "\n=== RESULT ===\n";
    std::cout << "Kth largest (heap): " << result1 << "\n";
    std::cout << "Kth largest (quickselect): " << result2 << "\n";

    return 0;
}
