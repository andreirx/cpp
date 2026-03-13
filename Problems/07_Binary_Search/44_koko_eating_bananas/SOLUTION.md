# Koko Eating Bananas - Solution

## The Core Insight

Binary search on the **answer space** (eating speed k), not the input array. For each candidate k, calculate if Koko can finish in h hours.

## Answer Space Binary Search

Instead of searching for an element, we search for the minimum valid value in a range.

```
Speed range: [1, max(piles)]
- Speed 1: always possible but maybe too slow
- Speed max(piles): definitely fast enough

Binary search for minimum speed that works.
```

## Approach: Binary Search on Speed

### Helper Function

```
canFinish(piles, speed, h):
  hours = 0
  For each pile:
    hours += ceil(pile / speed)
  Return hours <= h
```

### Algorithm Steps

```
1. left = 1, right = max(piles)
2. While left < right:
   a. mid = (left + right) / 2
   b. If canFinish(piles, mid, h):
      right = mid    // Try smaller speed
   c. Else:
      left = mid + 1 // Need faster speed
3. Return left
```

### Walkthrough Example

```
piles = [3, 6, 7, 11], h = 8

Speed range: [1, 11]

mid = 6: hours = ceil(3/6)+ceil(6/6)+ceil(7/6)+ceil(11/6)
              = 1 + 1 + 2 + 2 = 6 <= 8 ✓
  → right = 6

mid = 3: hours = 1 + 2 + 3 + 4 = 10 > 8 ✗
  → left = 4

mid = 5: hours = 1 + 2 + 2 + 3 = 8 <= 8 ✓
  → right = 5

mid = 4: hours = 1 + 2 + 2 + 3 = 8 <= 8 ✓
  → right = 4

left = 4, right = 4 → return 4
```

## Complexity Analysis

**Time: O(n × log(max(piles)))**
- Binary search: O(log(max))
- Each check: O(n)

**Space: O(1)**

## Ceiling Division Without Floating Point

```cpp
// ceil(a / b) = (a + b - 1) / b
int hours = (pile + speed - 1) / speed;
```

This avoids floating-point arithmetic.

## C++ Implementation

```cpp
int minEatingSpeed(vector<int>& piles, int h) {
    int left = 1;
    int right = *max_element(piles.begin(), piles.end());

    while (left < right) {
        int mid = left + (right - left) / 2;

        long long hours = 0;
        for (int pile : piles) {
            hours += (pile + mid - 1) / mid;
        }

        if (hours <= h) {
            right = mid;
        } else {
            left = mid + 1;
        }
    }

    return left;
}
```

## Why Binary Search Works

The `canFinish` function is **monotonic**:
- If speed k works, all speeds > k also work
- If speed k doesn't work, all speeds < k also don't work

This monotonicity enables binary search.

## Edge Cases

1. **h == piles.size()**: Each pile needs separate hour, speed = max(piles)
2. **Single pile**: Speed = ceil(pile / h)
3. **h very large**: Speed = 1 works
4. **All piles same size**: Straightforward calculation

## Pattern: Binary Search on Answer

This pattern appears in many problems:
- Minimum/maximum value that satisfies condition
- Capacity/speed/size optimization

Template:
```cpp
while (left < right) {
    int mid = (left + right) / 2;
    if (condition(mid)) {
        right = mid;  // For minimum
        // left = mid + 1; // For maximum
    } else {
        left = mid + 1;
    }
}
```
