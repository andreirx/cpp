# Invert Binary Tree (Binary Tree Mirror)

**Difficulty:** Easy
**Frequency:** High
**Category:** Tree, DFS, BFS

## Problem Statement

Given the `root` of a binary tree, invert the tree, and return its root.

## Constraints

- The number of nodes in the tree is in the range `[0, 100]`
- `-100 <= Node.val <= 100`

## Examples

### Example 1
```
Input: root = [4,2,7,1,3,6,9]
Output: [4,7,2,9,6,3,1]

     4              4
   /   \          /   \
  2     7   →    7     2
 / \   / \      / \   / \
1   3 6   9    9   6 3   1
```

### Example 2
```
Input: root = [2,1,3]
Output: [2,3,1]
```

### Example 3
```
Input: root = []
Output: []
```

## Key Insight

Inverting a tree means swapping left and right children at every node, recursively.

## Interview Context

**Interviewers often ask for BOTH recursive AND iterative solutions.** Be prepared to:
1. Write the recursive solution (simple)
2. Convert it to iterative using a stack or queue
3. Explain the time/space trade-offs
