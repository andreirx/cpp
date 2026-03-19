# Kth Smallest Element in BST - Solution

## The Core Insight

In-order traversal of BST visits nodes in **sorted order**. The kth node visited is the kth smallest.

## Approach 1: In-Order Traversal (Recursive)

### Why It Works

In-order: left → root → right
For BST: smallest → ... → largest

### Algorithm Steps

```
count = 0
result = -1

inorder(node, k):
  If node is null: return
  If result != -1: return  // Already found

  inorder(node.left, k)

  count++
  If count == k:
    result = node.val
    Return

  inorder(node.right, k)
```

### Walkthrough Example

```
BST:
      5
     / \
    3   6
   / \
  2   4
 /
1

k = 3

In-order visits: 1, 2, 3, 4, 5, 6
                 ↑  ↑  ↑
                 1  2  3rd smallest = 3
```

## Approach 2: Iterative In-Order

### Why Iterative?

- Avoids recursion stack
- Can exit immediately when found (cleaner early termination)

### Algorithm Steps

```cpp
stack<TreeNode*> s;
TreeNode* curr = root;

while (curr || !s.empty()) {
    // Go to leftmost
    while (curr) {
        s.push(curr);
        curr = curr->left;
    }

    // Process current
    curr = s.top(); s.pop();
    k--;
    if (k == 0) return curr->val;

    // Move to right subtree
    curr = curr->right;
}
```

### How the Explicit Stack Simulates Recursion

The recursive in-order is `inorder(left); visit(node); inorder(right)`. The
iterative version replaces the call stack with an explicit stack. The
correspondence:

**Inner `while (curr)` loop — simulates `inorder(left)` calls.**
In the recursive version, calling `inorder(node->left)` pushes a frame onto
the call stack and descends. The inner loop does the same: push node, move
to `node->left`, repeat. When `curr` becomes null, we've reached the
leftmost unprocessed node — the recursive version would return from the
base case here.

**Pop and process — simulates the "visit root" step.**
When the recursive `inorder(left)` returns, the call stack returns to the
parent frame, which visits the node. The explicit `pop()` does the same:
it retrieves the most recent node whose left subtree is fully explored.

**`curr = curr->right` — simulates `inorder(right)` call.**
After visiting, the recursive version calls `inorder(node->right)`. Setting
`curr = curr->right` starts the same process for the right subtree. If
`right` is null, the next iteration skips the inner loop and pops the next
ancestor — exactly as the recursive version would return from a null right
subtree and unwind one frame.

**Loop condition `curr || !s.empty()`.**
`curr` non-null means we are descending into a subtree (equivalent to being
inside a recursive call). Stack non-empty means there are ancestors still
waiting to be visited (equivalent to pending return addresses on the call
stack). When both are false, traversal is complete.

**Why this matters beyond this problem:** This same explicit-stack pattern
appears in iterative preorder, postorder, and BST validation (problem 22).
The inner push-left loop is the common skeleton. Preorder processes BEFORE
the inner loop (visit, then push). Postorder requires a second pass or a
"last visited" tracker because the node must wait for BOTH subtrees.

## Complexity Analysis

**Time: O(H + k)**
- H = height to reach leftmost node
- k = number of nodes to process
- Worst: O(n) if k = n or tree is skewed

**Space:**
- Recursive: O(H) call stack
- Iterative: O(H) explicit stack

## Follow-up: Frequent Calls

If `kthSmallest` is called frequently and tree is modified:

### Approach 1: Augment Tree with Subtree Sizes

```cpp
struct TreeNode {
    int val;
    int leftCount;  // Number of nodes in left subtree
    TreeNode *left, *right;
};

// Find kth smallest in O(H)
TreeNode* find(TreeNode* node, int k) {
    int leftSize = node->left ? node->left->leftCount + 1 : 0;

    if (k == leftSize + 1) return node;
    if (k <= leftSize) return find(node->left, k);
    return find(node->right, k - leftSize - 1);
}
```

- Time: O(H) per query
- Space: O(1) extra per node
- Insert/Delete: O(H) to update counts

### Approach 2: Use Order Statistic Tree

Self-balancing BST (Red-Black or AVL) augmented with subtree sizes. Maintains O(log n) for all operations.

## Edge Cases

1. **k = 1**: Return minimum (leftmost node)
2. **k = n**: Return maximum (rightmost node)
3. **Single node**: k must be 1
4. **k out of range**: Problem guarantees valid k

## C++ Implementation (Iterative)

```cpp
int kthSmallest(TreeNode* root, int k) {
    stack<TreeNode*> s;
    TreeNode* curr = root;

    while (curr || !s.empty()) {
        while (curr) {
            s.push(curr);
            curr = curr->left;
        }

        curr = s.top(); s.pop();
        if (--k == 0) return curr->val;
        curr = curr->right;
    }

    return -1;  // Should not reach
}
```

## Why In-Order Works for BST

```
     5
    / \
   3   7
  / \ / \
 1  4 6  8

In-order visits nodes in this order:
left(3) → 3 → right(3) within left(5)
Then 5
Then left(7) → 7 → right(7) within right(5)

Full order: 1, 3, 4, 5, 6, 7, 8
This is sorted!
```

The BST property guarantees: all left < root < all right. In-order traversal
respects this ordering. The proof is by structural induction:

**Base case:** An empty tree or single-node tree produces an empty or
single-element sequence. Trivially sorted.

**Inductive step:** Assume in-order traversal of the left subtree produces a
sorted sequence L, and in-order traversal of the right subtree produces a
sorted sequence R. In-order of the full tree is L + [root] + R. By the BST
property, every element in L is less than root, and every element in R is
greater than root. Since L is sorted and its maximum < root, and R is sorted
and its minimum > root, the concatenation L + [root] + R is sorted.

This is why in-order traversal is the natural iteration order for BSTs, and
why problems 22 (Validate BST) and this one both rely on it.
