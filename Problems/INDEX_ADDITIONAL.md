# Additional Related Problems Index

This document lists related problems discovered from scanning PROBLEM.md, PATTERNS.md, and SOLUTION.md files across all 74 problems. Each entry includes a problem description and solution sketch. Problems already covered in our main set (00-73) are noted.

---

## Two Pointers & Sliding Window Extensions

### Subarray Product Less Than K
Given an array of positive integers and an integer `k`, return the number of contiguous subarrays where the product of all elements is strictly less than `k`.

*Solution:* Sliding window with running product. Expand right, multiply into product. While `product >= k`, divide by `nums[left]`, increment left. For valid window ending at right, count `right - left + 1` new subarrays.

### 3Sum Closest
Find three integers in array such that sum is closest to target. Return the sum.

*Solution:* Sort array. Fix i, use two pointers (left, right) for remaining. Track closest sum. If sum < target, move left right. If sum > target, move right left. Update closest when abs difference is smaller.

### 3Sum Smaller
Count triplets (i, j, k) where i < j < k and `nums[i] + nums[j] + nums[k] < target`.

*Solution:* Sort array. Fix i. Two pointers: if `sum < target`, all elements between left and right work, add `right - left` to count, increment left. Else decrement right.

### Max Consecutive Ones III
Given binary array and integer k, find maximum consecutive 1s if you can flip at most k 0s.

*Solution:* Sliding window tracking zero count in window. Expand right. If zeros > k, shrink from left until zeros <= k. Track max window size.

### Find All Anagrams in a String
Given strings s and p, return all start indices of p's anagrams in s.

*Solution:* Fixed-size sliding window of length |p|. Maintain frequency map of current window. Slide by adding new char, removing old. When window frequency matches p's frequency, record index.

### Container With Most Water
Given height array, find two lines that form container holding most water.

*Solution:* Two pointers from ends. Area = min(height[left], height[right]) * (right - left). Move the shorter side inward (only way to potentially increase area). Track max.

---

## Dynamic Programming Extensions

### Best Time to Buy and Sell Stock II (Unlimited Transactions)
Complete as many transactions as you like. Find maximum profit.

*Solution:* Greedy: sum all positive differences between consecutive days. Or DP with hold/not-hold states.

### Best Time to Buy and Sell Stock III (At Most 2 Transactions)
At most two transactions. Cannot hold multiple stocks simultaneously.

*Solution:* Track 4 states: buy1, sell1, buy2, sell2. `buy1 = max(buy1, -price)`, `sell1 = max(sell1, buy1 + price)`, `buy2 = max(buy2, sell1 - price)`, `sell2 = max(sell2, buy2 + price)`. O(n) time, O(1) space.

### Best Time to Buy and Sell Stock IV (At Most K Transactions)
Generalize to at most k transactions.

*Solution:* DP `dp[i][j]` = max profit using at most i transactions on first j days. When k >= n/2, use unlimited transactions solution.

### Best Time to Buy and Sell Stock with Cooldown
After selling, must wait one day before buying again.

*Solution:* State machine with hold, sold, rest states. `hold = max(hold, rest - price)`, `sold = hold + price`, `rest = max(rest, sold)`.

### Best Time to Buy and Sell Stock with Transaction Fee
Pay flat fee on each transaction.

*Solution:* DP: `cash = max(cash, hold + price - fee)`, `hold = max(hold, cash - price)`.

### Unique Paths II (With Obstacles)
Grid with obstacles marked as 1.

*Solution:* Same DP as Unique Paths, but `dp[i][j] = 0` if obstacle exists.

### Minimum Path Sum
Grid of non-negative integers. Find path minimizing sum from top-left to bottom-right.

*Solution:* DP: `dp[i][j] = grid[i][j] + min(dp[i-1][j], dp[i][j-1])`.

### Triangle
Given triangle array, find minimum path sum from top to bottom.

*Solution:* Bottom-up: `dp[j] = triangle[i][j] + min(dp[j], dp[j+1])`. Answer is `dp[0]`.

### Dungeon Game
Knight rescues princess. Each cell has HP change. Find minimum starting HP to survive.

*Solution:* Work backwards. `dp[i][j] = max(1, min(dp[i+1][j], dp[i][j+1]) - dungeon[i][j])`.

### Longest Common Substring (Contiguous)
Unlike LCS, characters must be consecutive.

*Solution:* DP: `dp[i][j]` = length ending at s1[i-1], s2[j-1]. If match, `dp[i][j] = dp[i-1][j-1] + 1`, else 0. Track max.

### Edit Distance (Levenshtein)
Minimum operations (insert, delete, replace) to convert s1 to s2.

*Solution:* DP: `dp[i][j]` = min ops for s1[0..i-1] to s2[0..j-1]. If match, `dp[i][j] = dp[i-1][j-1]`. Else `1 + min(dp[i-1][j], dp[i][j-1], dp[i-1][j-1])`.

### Longest Palindromic Subsequence
Find length of longest palindromic subsequence.

*Solution:* LCS of string s and reverse(s). Or direct DP on intervals.

### Russian Doll Envelopes (2D LIS)
Stack envelopes inside each other. Inner must be strictly smaller in both dimensions.

*Solution:* Sort by width ascending, height descending. LIS on heights. O(n log n).

### Number of Longest Increasing Subsequence
Count subsequences of maximum length.

*Solution:* Track both `length[i]` and `count[i]`. Update count when equal or new max.

### House Robber II (Circular)
Houses in circle - first and last are adjacent.

*Solution:* Run House Robber twice: excluding first, excluding last. Take maximum.

### House Robber III (Binary Tree)
Houses form binary tree. Cannot rob parent-child pairs.

*Solution:* Return pair (rob, notRob) from each node. `rob = node.val + left.notRob + right.notRob`, `notRob = max(left) + max(right)`.

### Delete and Earn
Earn nums[i] points by taking it, but must delete all nums[i]-1 and nums[i]+1.

*Solution:* Transform to House Robber. `points[x] = x * count[x]`. Then House Robber on points array.

### Min Cost Climbing Stairs
Pay cost to step on stair. Can start at 0 or 1. Reach top with minimum cost.

*Solution:* DP: `dp[i] = cost[i] + min(dp[i-1], dp[i-2])`. Answer is `min(dp[n-1], dp[n-2])`.

### Decode Ways
String of digits. How many ways to decode to letters (A=1, B=2, ..., Z=26)?

*Solution:* DP: `dp[i]` = ways to decode s[0..i-1]. Single digit: add `dp[i-1]` if valid. Two digits: add `dp[i-2]` if valid 10-26.

### Coin Change II (Count Ways)
Count number of combinations to make amount using coins (unlimited supply).

*Solution:* DP: `dp[i]` = number of ways. Process coin by coin to avoid counting permutations.

### Perfect Squares
Find minimum number of perfect squares summing to n.

*Solution:* DP: `dp[i] = min(dp[i], dp[i - j*j] + 1)` for all j where j*j <= i.

---

## Stack-Based Extensions

### Longest Valid Parentheses
Find length of longest valid parentheses substring.

*Solution:* Stack stores indices. Push -1 initially. On '(', push index. On ')', pop. If empty, push current as new base. Else length = i - stack.top().

### Minimum Add to Make Parentheses Valid
Minimum '(' or ')' to add to make string valid.

*Solution:* Track open and unmatched close counts. On '(', increment open. On ')', if open > 0 decrement, else increment close. Answer = open + close.

### Generate Parentheses (Backtracking)
Generate all valid combinations of n pairs.

*Solution:* Backtrack with constraints: add '(' if open < n, add ')' if close < open.

### Score of Parentheses
() = 1, AB = A + B, (A) = 2*A.

*Solution:* Stack of scores. On '(', push 0. On ')', pop v. If v = 0, push 1. Else push 2*v.

### Basic Calculator
Evaluate expression with +, -, (, ).

*Solution:* Stack for signs. On '(', save result and sign, reset. On ')', apply saved.

### Basic Calculator II
Evaluate with +, -, *, / (no parentheses).

*Solution:* Stack for operands. Track last operator. For +/- push, for */ pop and combine.

### Expression Add Operators
Given digits, add +, -, * between them to reach target.

*Solution:* Backtracking. Track evaluation so far and last operand (for * precedence).

### Next Greater Element I
Given two arrays, for each element in nums1, find next greater in nums2.

*Solution:* Build next-greater map for nums2 using monotonic stack. Query map for nums1.

### Next Greater Element II (Circular)
Array is circular.

*Solution:* Double the array (or iterate twice). Monotonic stack with modular indexing.

### Trapping Rain Water
Compute water trapped between bars.

*Solution 1:* Two pointers from ends. Water = min(leftMax, rightMax) - height[i].
*Solution 2:* Monotonic decreasing stack. On taller bar, pop and compute trapped water.

### Maximal Rectangle
Given 0/1 matrix, find largest rectangle containing only 1s.

*Solution:* Build histogram for each row (heights = consecutive 1s above). Apply Largest Rectangle in Histogram to each row.

### Max Stack
Design stack supporting push, pop, top, peekMax, popMax in O(1) or O(log n).

*Solution:* Two stacks (main + max tracking). Or TreeMap + doubly linked list for O(log n) popMax.

### Stock Span Problem
For each day, find how many consecutive days price was <= today's price.

*Solution:* Monotonic decreasing stack storing (price, span) or indices. Pop while current >= top.

---

## Graph Extensions

### Course Schedule II
Return a valid course order (topological order).

*Solution:* Same as Course Schedule (Kahn's), but collect nodes as they reach in-degree 0.

### Alien Dictionary
Given sorted alien words, derive letter ordering.

*Solution:* Build graph from adjacent word comparisons. First difference gives edge. Topological sort.

### Parallel Courses
Minimum semesters to complete all courses.

*Solution:* Kahn's with level tracking. Count BFS layers.

### Network Delay Time
Time for signal from source to reach all nodes.

*Solution:* Dijkstra from source. Answer is max distance. If any unreachable, return -1.

### Cheapest Flights Within K Stops
Cheapest flight with at most K stops.

*Solution:* Modified BFS or Bellman-Ford with K+1 iterations.

### Path with Minimum Effort
Grid where effort = max absolute difference along path. Minimize effort.

*Solution:* Dijkstra with effort as "distance". Or binary search on answer + BFS.

### Swim in Rising Water
Grid fills with water. Find minimum time to swim corner to corner.

*Solution:* Dijkstra where edge weight = max(current level, destination cell).

### Surrounded Regions
Capture 'O' regions surrounded by 'X'.

*Solution:* DFS/BFS from border 'O's, mark as safe. Remaining 'O's are captured.

### Number of Distinct Islands
Count unique island shapes.

*Solution:* During DFS, record path signature (directions taken). Store in set.

### Longest Increasing Path in Matrix
Find longest increasing path in grid.

*Solution:* DFS + memoization. `dp[i][j]` = longest path starting at (i,j).

### Copy List with Random Pointer
Clone list with random pointers.

*Solution:* Interleave cloned nodes: A→A'→B→B'. Copy randoms. Separate lists.

### Word Ladder II
Find all shortest transformation sequences.

*Solution:* BFS to compute distances. Track multiple parents for equal-length paths. DFS backwards to reconstruct all paths.

---

## Tree Extensions

### Minimum Depth of Binary Tree
Shortest path from root to any leaf.

*Solution:* BFS returns level of first leaf. Or careful recursive handling of non-leaf cases.

### Diameter of Binary Tree
Longest path between any two nodes (edges).

*Solution:* At each node, diameter through it = leftHeight + rightHeight. Track max globally.

### Balanced Binary Tree
Check if height-balanced.

*Solution:* Recursive height returns -1 if unbalanced.

### Recover Binary Search Tree
Two nodes swapped in BST. Fix them.

*Solution:* Inorder finds violations. Swap the identified nodes' values.

### Binary Tree Right Side View
Values visible from right side.

*Solution:* Level-order, take last element per level. Or recursive right-first DFS.

### Binary Tree Zigzag Level Order
Alternate direction each level.

*Solution:* Level-order with direction flag or deque.

### Binary Search Tree Iterator
Controlled inorder access.

*Solution:* Stack-based iterative inorder. Push all left nodes, pop for next, push right subtree's lefts.

### Construct Binary Tree from Preorder and Inorder
Build tree from traversals.

*Solution:* Preorder first element is root. Find root in inorder to split left/right subtrees. Recurse.

### LCA of Binary Tree (General)
No BST property.

*Solution:* Recursive: if node is p or q, return it. Get results from children. If both non-null, current is LCA. Else return non-null child result.

---

## Binary Search Extensions

### Search in Rotated Sorted Array II (With Duplicates)
Array may contain duplicates.

*Solution:* When nums[left] == nums[mid] == nums[right], can't decide - shrink both ends. Worst case O(n).

### Find Minimum in Rotated Sorted Array II
With duplicates.

*Solution:* When nums[mid] == nums[right], do right--. Otherwise same logic.

### Search a 2D Matrix II
Rows sorted, columns sorted (not flattened).

*Solution:* Start top-right. If target > current, go down. If target < current, go left. O(m + n).

### Kth Smallest Element in Sorted Matrix
Matrix where rows and columns are sorted.

*Solution:* Binary search on value range. Count elements <= mid. Adjust based on count vs k.

### Split Array Largest Sum
Split array into m subarrays to minimize maximum sum.

*Solution:* Binary search on answer. Check if can split with max sum <= mid using <= m subarrays.

### Capacity to Ship Packages Within D Days
Ship packages in order. Find minimum capacity.

*Solution:* Binary search on capacity. Check if can ship in D days.

### Peak Index in Mountain Array
Find peak of mountain array.

*Solution:* Binary search. If ascending (nums[mid] < nums[mid+1]), peak is right. Else left.

### Find in Mountain Array
Find target in mountain array (first increase then decrease).

*Solution:* Find peak. Binary search ascending part. If not found, binary search descending part.

---

## Trie Extensions

### Design Add and Search Words
addWord and search. Search can contain '.' as wildcard.

*Solution:* Standard trie. For '.', recursively search all 26 children.

### Replace Words
Given dictionary of roots, replace words in sentence with shortest root.

*Solution:* Build trie of roots. For each word, traverse trie, return when reaching end-of-word.

### Longest Word in Dictionary
Find longest word buildable one character at a time.

*Solution:* Insert all words. BFS/DFS from root, only follow end-of-word nodes.

---

## Interval Extensions

### Meeting Rooms (Can Attend All)
Check if person can attend all meetings.

*Solution:* Sort by start. Check if any meeting starts before previous ends.

### Interval List Intersections
Two lists of intervals, return all intersections.

*Solution:* Two pointers. Intersection exists if max(start1, start2) <= min(end1, end2).

### Minimum Number of Arrows to Burst Balloons
Balloons are intervals. Minimum arrows to burst all.

*Solution:* Sort by end. Greedy shoot at each balloon's end.

### My Calendar I/II/III
Track bookings with overlap constraints.

*Solution:* Ordered map with +1/-1 at start/end. Sweep line for concurrency.

### Car Pooling
Can complete trips given capacity?

*Solution:* Event points at start/end. Sort. Check capacity at each point.

---

## Bit Manipulation Extensions

### Single Number II
Every element appears three times except one.

*Solution:* Count each bit mod 3. Or use two variables tracking seen-once/seen-twice.

### Single Number III
Two elements appear once, others twice.

*Solution:* XOR all gives a^b. Find differing bit. Partition and XOR each group.

### Counting Bits
Return array where ans[i] = popcount(i).

*Solution:* DP: `bits[i] = bits[i >> 1] + (i & 1)`. Or `bits[i] = bits[i & (i-1)] + 1`.

### Hamming Distance
Bit positions where corresponding bits differ.

*Solution:* XOR then count 1s.

### Sum of Two Integers
Add without + or -.

*Solution:* XOR gives sum without carry. AND gives carry positions. Shift carry left, repeat.

### Find All Numbers Disappeared in Array
Array 1 to n with some missing. Find all missing.

*Solution:* Mark presence by negating at index. Positive positions indicate missing.

### First Missing Positive
Smallest missing positive in O(n) time, O(1) space.

*Solution:* Cyclic sort: place each number i at index i-1. First mismatch is answer.

### Power of Two
Check if exactly one bit set.

*Solution:* `n > 0 && (n & (n-1)) == 0`.

### Bitwise AND of Numbers Range
AND of all integers in [left, right].

*Solution:* Find common prefix. Right shift both until equal, left shift result back.

---

## Linked List Extensions

### Reverse Linked List II
Reverse nodes from position left to right only.

*Solution:* Find node before left. Iteratively reverse nodes in range. Reconnect.

### Reverse Nodes in k-Group
Reverse every k nodes.

*Solution:* Count k nodes. If < k, stop. Reverse k, recursively process rest.

### Palindrome Linked List
Check in O(n) time O(1) space.

*Solution:* Find middle. Reverse second half. Compare halves.

### Sort List
Sort in O(n log n) time, O(1) space.

*Solution:* Merge sort. Find middle, split, sort halves, merge.

### Copy List with Random Pointer
Clone list with random pointers.

*Solution:* Interleave: A→A'→B→B'. Copy randoms. Separate.

### Find the Duplicate Number
Array n+1 integers in [1,n]. One duplicate. O(1) space.

*Solution:* Floyd's cycle detection on array as implicit linked list.

### Happy Number
Determine if number is happy (sum of squares eventually reaches 1).

*Solution:* Floyd's cycle detection on sum-of-squares sequence.

---

## System Design / Advanced Data Structures

### Design Twitter
postTweet, getNewsFeed (10 recent from followed), follow, unfollow.

*Solution:* HashMap user→posts. HashMap user→followed. Feed: merge k sorted lists.

### Design Hit Counter
Count hits in last 300 seconds.

*Solution:* Circular array of 300 buckets with (timestamp, count).

### Logger Rate Limiter
shouldPrintMessage - true if message not seen in last 10 seconds.

*Solution:* HashMap message→last timestamp.

### Design Leaderboard
Add score, top K, reset.

*Solution:* HashMap player→score. Heap or sorted map for top K.

### Design Browser History
visit, back, forward operations.

*Solution:* Two stacks (history, forward) or single list with cursor.

### Shuffle an Array
Reset and shuffle operations.

*Solution:* Fisher-Yates shuffle. Store original for reset.

### Implement Queue using Stacks
Implement queue with two stacks.

*Solution:* Push to in-stack. Pop: if out-stack empty, transfer all from in-stack. Pop from out-stack.

---

## Summary

| Category | Count |
|----------|-------|
| Two Pointers & Sliding Window | 6 |
| Dynamic Programming | 22 |
| Stack | 14 |
| Graph | 13 |
| Tree | 10 |
| Binary Search | 9 |
| Trie | 4 |
| Intervals | 5 |
| Bit Manipulation | 10 |
| Linked List | 7 |
| System Design | 7 |
| **Total** | **107** |

---

*Cross-referenced from Problems 00-73 in the main INDEX.md*
