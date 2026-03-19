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

## Why Binary Search Works: The Monotonic Predicate

The `canFinish` function is **monotonic**: if speed k works, all speeds > k
also work; if speed k fails, all speeds < k also fail. This is the sole
prerequisite for binary search. Not sorted data — monotonicity of a predicate.

### The Paradigm Shift

Standard binary search (as in problems 41-43) searches for an **element** in a
sorted collection. The sorted array is the input, and the algorithm asks "is
this the element I want?"

Binary search on a monotonic predicate is fundamentally different. There is no
sorted array. Instead:

1. **A domain of candidate answers** — here, integers [1, max(piles)]
2. **A predicate function** P(x) that returns true or false for each candidate
3. **Monotonicity** — there exists a threshold T such that:
   - P(x) = false for all x < T
   - P(x) = true for all x >= T
   (or the reverse, depending on the problem)

The goal is to find T: the boundary where the predicate flips.

```
Speed:     1    2    3    4    5    6    7    8    9   10   11
P(speed): [F]  [F]  [F]  [T]  [T]  [T]  [T]  [T]  [T]  [T]  [T]
                          ↑
                     threshold T = 4 (minimum valid speed)
```

Binary search does not care what the predicate computes internally. It only
needs the false-false-...-true-true-... structure. Each probe at `mid`
determines which side of T it falls on and halves the search space.

### Standard Binary Search Is a Special Case

Searching for element `target` in sorted array `A` is equivalent to:

```
Domain:    indices [0, n-1]
Predicate: P(i) = (A[i] >= target)
Monotonicity: guaranteed because A is sorted
```

The first index where P(i) = true is `lower_bound`. The element search just
adds an equality check. Every sorted-array binary search is implicitly a
predicate search — the paradigm here is the general form.

### Why Monotonicity Is the Prerequisite

If the predicate is not monotonic, binary search gives a wrong answer:

```
Speed:     1    2    3    4    5    6    7
P(speed): [F]  [T]  [F]  [T]  [T]  [F]  [T]
```

Probing mid=4 gives true, so binary search moves left. But P(3)=false and
P(2)=true — the boundary is not unique. Binary search assumes a single
transition point. Without monotonicity, the search space cannot be halved
because a true result does not imply all values to one side are also true.

**Proving monotonicity for this problem:** If Koko can finish at speed k, then
at speed k+1 she spends `ceil(pile/(k+1)) <= ceil(pile/k)` hours on every pile
(larger denominator, same or smaller ceiling). Total hours is a sum of
non-increasing terms, so it is non-increasing. The predicate `hours <= h`
transitions from false to true at exactly one speed, and stays true for all
higher speeds.

### The `left < right` Loop vs `left <= right`

Element search uses `left <= right` because the answer is an exact match —
terminate when found. Predicate search uses `left < right` because the answer
is a boundary — when `left == right`, that single remaining candidate IS the
boundary. There is no "not found" case; the boundary always exists within
[1, max(piles)].

The template difference:

```
Element search:                    Predicate search:
while (left <= right)              while (left < right)
  if (found) return mid              if (P(mid)) right = mid
  if (too small) left = mid+1        else left = mid + 1
  if (too large) right = mid-1     return left
return -1
```

In element search, `right = mid - 1` because mid was checked and rejected.
In predicate search, `right = mid` because mid satisfies the predicate and
might be the minimum — cannot discard it.

## Edge Cases

1. **h == piles.size()**: Each pile needs separate hour, speed = max(piles)
2. **Single pile**: Speed = ceil(pile / h)
3. **h very large**: Speed = 1 works
4. **All piles same size**: Straightforward calculation

## Pattern: Binary Search on Answer

This pattern appears whenever the problem asks for a minimum or maximum value
satisfying a condition, and the condition is monotonic over the value range.

**Recognizing the pattern:** The problem says "minimum speed," "maximum
distance," "smallest capacity," or similar. There is a feasibility check that
is monotonic in the answer variable. You are not searching a data structure —
you are searching the number line.

**Template for finding minimum valid value:**
```cpp
while (left < right) {
    int mid = left + (right - left) / 2;
    if (feasible(mid)) {
        right = mid;      // mid works, try smaller
    } else {
        left = mid + 1;   // mid fails, need larger
    }
}
return left;  // smallest value where feasible() is true
```

**Template for finding maximum valid value:**
```cpp
while (left < right) {
    int mid = left + (right - left + 1) / 2;  // Round UP
    if (feasible(mid)) {
        left = mid;       // mid works, try larger
    } else {
        right = mid - 1;  // mid fails, need smaller
    }
}
return left;  // largest value where feasible() is true
```

**Why round up for maximum:** When `left + 1 == right` and `feasible(left)` is
true, `mid = left + (right - left) / 2 = left` (floor). Then `left = mid =
left` — infinite loop. Rounding up gives `mid = right`, breaking the tie.
This asymmetry exists because `left = mid` (keep mid) vs `left = mid + 1`
(discard mid) have different convergence behavior.

**Problems using this pattern in this set:** Koko Eating Bananas (this
problem), Split Array Largest Sum, Capacity to Ship Packages, Magnetic Force
Between Two Balls, Minimized Maximum of Products Distributed.
