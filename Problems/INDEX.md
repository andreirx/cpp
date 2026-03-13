# Algorithm Problems Index

**74 Problems** organized by category for C++ interview preparation.

Each problem contains:
- `PROBLEM.md` - Problem statement and constraints
- `PATTERNS.md` - Recognition patterns and interview tips
- `SOLUTION.md` - Step-by-step solution approach
- `USAGES.md` - Real-world applications
- `solution.cpp` - C++11 implementation with state visualization
- `input*.txt` - Test cases
- `Makefile` - Build and run commands

---

## Category 01: HashMap / Two Pointer / Array (9 problems)

| # | Problem | Core Technique | Complexity |
|---|---------|----------------|------------|
| 00 | [Hash Table Implementation](01_HashMap_TwoPointer_Array/00_hash_table_implementation/) | Chaining, Open Addressing | O(1) avg |
| 01 | [Two Sum](01_HashMap_TwoPointer_Array/01_two_sum/) | HashMap complement lookup | O(n) |
| 02 | [Two Sum II (Sorted)](01_HashMap_TwoPointer_Array/02_two_sum_ii_sorted/) | Two pointers convergence | O(n) |
| 03 | [Three Sum](01_HashMap_TwoPointer_Array/03_three_sum/) | Sort + Two pointers | O(n²) |
| 04 | [Group Anagrams](01_HashMap_TwoPointer_Array/04_group_anagrams/) | Sorted key / Count key | O(nk log k) |
| 05 | [Top K Frequent Elements](01_HashMap_TwoPointer_Array/05_top_k_frequent_elements/) | Bucket sort / Min-heap | O(n) |
| 06 | [Valid Anagram](01_HashMap_TwoPointer_Array/06_valid_anagram/) | Character counting | O(n) |
| 07 | [Contains Duplicate](01_HashMap_TwoPointer_Array/07_contains_duplicate/) | HashSet | O(n) |
| 08 | [Product of Array Except Self](01_HashMap_TwoPointer_Array/08_product_of_array_except_self/) | Prefix/Suffix products | O(n) |

---

## Category 02: Sliding Window (5 problems)

| # | Problem | Core Technique | Complexity |
|---|---------|----------------|------------|
| 09 | [Longest Substring Without Repeating](02_Sliding_Window/09_longest_substring_without_repeating/) | Variable window + HashMap | O(n) |
| 10 | [Minimum Window Substring](02_Sliding_Window/10_minimum_window_substring/) | Variable window + frequency maps | O(n) |
| 11 | [Max Sum Subarray of Size K](02_Sliding_Window/11_max_sum_subarray_size_k/) | Fixed window sliding | O(n) |
| 12 | [Longest Repeating Character Replacement](02_Sliding_Window/12_longest_repeating_character_replacement/) | Variable window + max frequency | O(n) |
| 13 | [Permutation in String](02_Sliding_Window/13_permutation_in_string/) | Fixed window + frequency matching | O(n) |

---

## Category 03: Graph Traversal - DFS / BFS (6 problems)

| # | Problem | Core Technique | Complexity |
|---|---------|----------------|------------|
| 14 | [Number of Islands](03_Graph_Traversal_DFS_BFS/14_number_of_islands/) | DFS/BFS flood fill | O(mn) |
| 15 | [Max Area of Island](03_Graph_Traversal_DFS_BFS/15_max_area_of_island/) | DFS with area counting | O(mn) |
| 16 | [Clone Graph](03_Graph_Traversal_DFS_BFS/16_clone_graph/) | DFS/BFS + HashMap | O(V+E) |
| 17 | [Course Schedule](03_Graph_Traversal_DFS_BFS/17_course_schedule/) | Topological sort / Cycle detection | O(V+E) |
| 18 | [Word Ladder](03_Graph_Traversal_DFS_BFS/18_word_ladder/) | BFS shortest path | O(M²×N) |
| 19 | [Pacific Atlantic Water Flow](03_Graph_Traversal_DFS_BFS/19_pacific_atlantic_water_flow/) | Multi-source BFS from edges | O(mn) |

---

## Category 04: Tree Traversal & BST (7 problems)

| # | Problem | Core Technique | Complexity |
|---|---------|----------------|------------|
| 20 | [Invert Binary Tree](04_Tree_Traversal_BST/20_invert_binary_tree/) | Recursive swap | O(n) |
| 21 | [Maximum Depth of Binary Tree](04_Tree_Traversal_BST/21_max_depth_binary_tree/) | Recursive depth | O(n) |
| 22 | [Validate BST](04_Tree_Traversal_BST/22_validate_bst/) | Range validation / In-order | O(n) |
| 23 | [Lowest Common Ancestor BST](04_Tree_Traversal_BST/23_lowest_common_ancestor_bst/) | Value-based navigation | O(h) |
| 24 | [Binary Tree Level Order](04_Tree_Traversal_BST/24_binary_tree_level_order/) | BFS with level tracking | O(n) |
| 25 | [Serialize/Deserialize Binary Tree](04_Tree_Traversal_BST/25_serialize_deserialize_binary_tree/) | Preorder with null markers | O(n) |
| 26 | [Kth Smallest in BST](04_Tree_Traversal_BST/26_kth_smallest_in_bst/) | In-order traversal | O(h+k) |

---

## Category 05: Dynamic Programming (8 problems)

| # | Problem | Core Technique | Complexity |
|---|---------|----------------|------------|
| 27 | [Best Time to Buy and Sell Stock](05_Dynamic_Programming/27_best_time_buy_sell_stock/) | Running minimum | O(n) |
| 28 | [Climbing Stairs](05_Dynamic_Programming/28_climbing_stairs/) | Fibonacci DP | O(n) |
| 29 | [Coin Change](05_Dynamic_Programming/29_coin_change/) | Unbounded knapsack | O(amount×n) |
| 30 | [Longest Increasing Subsequence](05_Dynamic_Programming/30_longest_increasing_subsequence/) | DP / Binary search | O(n log n) |
| 31 | [Jump Game / Minimum Jumps](05_Dynamic_Programming/31_minimum_jump_game/) | Greedy BFS-like | O(n) |
| 32 | [Unique Paths](05_Dynamic_Programming/32_unique_paths/) | 2D DP / Combinatorics | O(mn) |
| 33 | [House Robber](05_Dynamic_Programming/33_house_robber/) | Skip-or-take DP | O(n) |
| 34 | [Longest Common Subsequence](05_Dynamic_Programming/34_longest_common_subsequence/) | 2D DP | O(mn) |

---

## Category 06: Stack-Based Problems (6 problems)

| # | Problem | Core Technique | Complexity |
|---|---------|----------------|------------|
| 35 | [Valid Parentheses](06_Stack_Based/35_valid_parentheses/) | Stack matching | O(n) |
| 36 | [Min Stack](06_Stack_Based/36_min_stack/) | Auxiliary min stack | O(1) ops |
| 37 | [Evaluate Reverse Polish Notation](06_Stack_Based/37_evaluate_reverse_polish_notation/) | Operand stack | O(n) |
| 38 | [Daily Temperatures](06_Stack_Based/38_daily_temperatures/) | Monotonic decreasing stack | O(n) |
| 39 | [Largest Rectangle in Histogram](06_Stack_Based/39_largest_rectangle_histogram/) | Monotonic increasing stack | O(n) |
| 40 | [Middle Stack](06_Stack_Based/40_middle_stack/) | Two deques / DLL with mid pointer | O(1) ops |

---

## Category 07: Binary Search (5 problems)

| # | Problem | Core Technique | Complexity |
|---|---------|----------------|------------|
| 41 | [Search in Rotated Sorted Array](07_Binary_Search/41_search_rotated_sorted_array/) | Modified binary search | O(log n) |
| 42 | [Find Minimum in Rotated Array](07_Binary_Search/42_find_min_rotated_sorted_array/) | Binary search for pivot | O(log n) |
| 43 | [Search a 2D Matrix](07_Binary_Search/43_search_2d_matrix/) | 1D binary search on 2D | O(log mn) |
| 44 | [Koko Eating Bananas](07_Binary_Search/44_koko_eating_bananas/) | Binary search on answer | O(n log m) |
| 45 | [Find Peak Element](07_Binary_Search/45_find_peak_element/) | Binary search uphill | O(log n) |

---

## Category 08: Linked List (5 problems)

| # | Problem | Core Technique | Complexity |
|---|---------|----------------|------------|
| 46 | [Reverse Linked List](08_Linked_List/46_reverse_linked_list/) | Iterative pointer reversal | O(n) |
| 47 | [Merge Two Sorted Lists](08_Linked_List/47_merge_two_sorted_lists/) | Dummy node + merge | O(n+m) |
| 48 | [Merge K Sorted Lists](08_Linked_List/48_merge_k_sorted_lists/) | Min-heap / Divide & conquer | O(N log k) |
| 49 | [Detect Cycle in Linked List](08_Linked_List/49_detect_cycle_linked_list/) | Floyd's fast/slow pointers | O(n) |
| 50 | [LRU Cache](08_Linked_List/50_lru_cache/) | HashMap + Doubly linked list | O(1) ops |

---

## Category 09: Trie (Prefix Tree) (2 problems)

| # | Problem | Core Technique | Complexity |
|---|---------|----------------|------------|
| 51 | [Implement Trie](09_Trie/51_implement_trie/) | Trie node with children array | O(m) ops |
| 52 | [Word Search II](09_Trie/52_word_search_ii/) | Trie + DFS backtracking | O(mn × 4^L) |

---

## Category 10: Interval Problems (4 problems)

| # | Problem | Core Technique | Complexity |
|---|---------|----------------|------------|
| 53 | [Merge Intervals](10_Interval_Problems/53_merge_intervals/) | Sort + linear merge | O(n log n) |
| 54 | [Insert Interval](10_Interval_Problems/54_insert_interval/) | Three-phase processing | O(n) |
| 55 | [Non-Overlapping Intervals](10_Interval_Problems/55_non_overlapping_intervals/) | Greedy by end time | O(n log n) |
| 56 | [Meeting Rooms II](10_Interval_Problems/56_meeting_rooms_ii/) | Sweep line / Min-heap | O(n log n) |

---

## Category 11: Bit Manipulation (4 problems)

| # | Problem | Core Technique | Complexity |
|---|---------|----------------|------------|
| 57 | [Single Number](11_Bit_Manipulation/57_single_number/) | XOR all elements | O(n) |
| 58 | [Number of 1 Bits](11_Bit_Manipulation/58_number_of_1_bits/) | Brian Kernighan's algorithm | O(k) |
| 59 | [Reverse Bits](11_Bit_Manipulation/59_reverse_bits/) | Bit-by-bit / Divide & conquer | O(1) |
| 60 | [Missing Number](11_Bit_Manipulation/60_missing_number/) | XOR / Sum formula | O(n) |

---

## Category 12: Heap / Priority Queue (2 problems)

| # | Problem | Core Technique | Complexity |
|---|---------|----------------|------------|
| 61 | [Kth Largest Element](12_Heap_Priority_Queue/61_kth_largest_element/) | Min-heap of size k / Quickselect | O(n log k) |
| 62 | [Dijkstra's Shortest Path](12_Heap_Priority_Queue/62_dijkstra_shortest_path/) | Min-heap + greedy | O((V+E) log V) |

---

## Category 13: Advanced O(1) Data Structures (11 problems)

| # | Problem | Core Technique | Complexity |
|---|---------|----------------|------------|
| 63 | [LFU Cache](13_Advanced_O1_DataStructures/63_lfu_cache/) | 3 HashMaps + Bucket lists | O(1) ops |
| 64 | [Insert Delete GetRandom O(1)](13_Advanced_O1_DataStructures/64_insert_delete_getrandom/) | HashMap + Vector swap-and-pop | O(1) ops |
| 65 | [All O'one Data Structure](13_Advanced_O1_DataStructures/65_all_oone_data_structure/) | Bucket doubly-linked list | O(1) ops |
| 66 | [Time-Based Key-Value Store](13_Advanced_O1_DataStructures/66_time_based_keyvalue_store/) | HashMap + Binary search | O(log n) get |
| 67 | [Snapshot Array](13_Advanced_O1_DataStructures/67_snapshot_array/) | Delta storage pattern | O(log S) get |
| 68 | [Bloom Filter](13_Advanced_O1_DataStructures/68_bloom_filter/) | Probabilistic bit array | O(k) ops |
| 69 | [Range Module](13_Advanced_O1_DataStructures/69_range_module/) | Ordered map interval merge | O(n) worst |
| 70 | [Design File System](13_Advanced_O1_DataStructures/70_design_file_system/) | Trie (hierarchical namespace) | O(path) |
| 71 | [Dinner Plate Stacks](13_Advanced_O1_DataStructures/71_dinner_plate_stacks/) | Min-heap for leftmost tracking | O(log n) |
| 72 | [Design Text Editor](13_Advanced_O1_DataStructures/72_design_text_editor/) | Two-stack cursor model | O(k) ops |
| 73 | [Rate Limiter](13_Advanced_O1_DataStructures/73_rate_limiter/) | Sliding window timestamp queue | O(1) amortized |

---

## Quick Reference by Difficulty

### Warm-up (15 min)
01, 06, 07, 20, 21, 28, 35, 46, 57, 58, 60

### Standard (20-30 min)
02, 03, 04, 05, 08, 09,
11, 12, 13, 14, 15, 17,
22, 23, 24, 26, 27, 29,
31, 32, 33, 36, 37, 38,
41, 42, 43, 44, 45, 47,
49, 51, 53, 54, 55, 56, 59, 61

### Challenging (30-45 min)
00, 10, 16, 18, 19, 25, 30,
34, 39, 40, 48, 50, 52, 62

### System Design / Advanced (45+ min)
63, 64, 65, 66, 67,
68, 69, 70, 71, 72, 73

---

## Study Path Recommendation

1. **Foundation**: Start with Category 01 (HashMap patterns)
2. **Core Patterns**: Categories 02-05 (Sliding Window, Graph, Tree, DP)
3. **Stack Mastery**: Category 06 (monotonic stack is common)
4. **Binary Search Variants**: Category 07
5. **Linked List & Trie**: Categories 08-09
6. **Intervals & Bits**: Categories 10-11
7. **Advanced**: Categories 12-13 (system design flavor)

