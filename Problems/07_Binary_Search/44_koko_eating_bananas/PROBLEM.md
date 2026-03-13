# Koko Eating Bananas

**Difficulty:** Medium
**Category:** Binary Search

## Problem Statement
Koko has piles of bananas and h hours. Find minimum eating speed k to finish all.

## Key Insight
**Binary search on answer space**. Search for minimum k where total hours <= h.

```cpp
int minEatingSpeed(vector<int>& piles, int h) {
    int left = 1, right = *max_element(piles.begin(), piles.end());

    while (left < right) {
        int mid = left + (right - left) / 2;

        if (canFinish(piles, mid, h)) {
            right = mid;
        } else {
            left = mid + 1;
        }
    }
    return left;
}

bool canFinish(vector<int>& piles, int k, int h) {
    int hours = 0;
    for (int pile : piles) {
        hours += (pile + k - 1) / k;  // Ceiling division
    }
    return hours <= h;
}
```

Binary search on answer: when property is monotonic, binary search the threshold!
