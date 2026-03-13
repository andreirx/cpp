# Kth Largest Element in Array

**Difficulty:** Medium
**Category:** Heap, Quickselect

## Problem Statement
Find the kth largest element in an unsorted array.

## Solutions

### Min Heap - O(n log k)
```cpp
int findKthLargest(vector<int>& nums, int k) {
    priority_queue<int, vector<int>, greater<int>> minHeap;

    for (int num : nums) {
        minHeap.push(num);
        if (minHeap.size() > k) {
            minHeap.pop();
        }
    }
    return minHeap.top();
}
```

### Quickselect - O(n) average
```cpp
int findKthLargest(vector<int>& nums, int k) {
    int target = nums.size() - k;  // kth largest = (n-k)th smallest
    return quickselect(nums, 0, nums.size() - 1, target);
}

int quickselect(vector<int>& nums, int left, int right, int k) {
    int pivot = partition(nums, left, right);
    if (pivot == k) return nums[k];
    if (pivot < k) return quickselect(nums, pivot + 1, right, k);
    return quickselect(nums, left, pivot - 1, k);
}

int partition(vector<int>& nums, int left, int right) {
    int pivot = nums[right];
    int i = left;
    for (int j = left; j < right; j++) {
        if (nums[j] <= pivot) {
            swap(nums[i++], nums[j]);
        }
    }
    swap(nums[i], nums[right]);
    return i;
}
```
