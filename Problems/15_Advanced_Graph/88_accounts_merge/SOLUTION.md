# Accounts Merge - Solution

## The Core Insight

Two accounts belong to the same person if they share ANY email. This is a connectivity problem: emails are nodes, shared emails create edges, find connected components.

## Problem Restatement

Given groups of emails (accounts), merge groups that share common emails. Return merged groups with sorted emails.

## Approach: Union-Find with String Mapping

### Why Union-Find?

- Natural fit: "same account if common email" = connectivity
- Efficient: O(alpha(n)) per union/find
- Handles transitive merging automatically

### Challenge: String Keys

Union-Find typically uses integer arrays. Emails are strings.
Solution: Map each unique email to an integer ID.

### Data Structures

```cpp
unordered_map<string, int> emailToId;     // "a@b.com" -> 0
unordered_map<string, string> emailToName; // "a@b.com" -> "John"
vector<int> parent;  // Union-Find parent
vector<int> rank_;   // Union-Find rank
```

### Algorithm

```
Phase 1: Assign IDs and union
  For each account [name, email1, email2, ...]:
    For each email:
      If new email: assign next ID
      Record email -> name mapping
    Union all emails in this account (via their IDs)

Phase 2: Group by root
  For each email:
    root = find(emailToId[email])
    components[root].push_back(email)

Phase 3: Build result
  For each component:
    name = emailToName[any email]
    Sort emails
    Result entry = [name, sorted_emails...]
```

### Walkthrough Example

```
accounts = [
  ["John", "a@m", "b@m"],
  ["John", "b@m", "c@m"],
  ["Mary", "d@m"]
]

Phase 1: Assign IDs and union
  Account 0: ["John", "a@m", "b@m"]
    emailToId["a@m"] = 0
    emailToId["b@m"] = 1
    emailToName["a@m"] = emailToName["b@m"] = "John"
    union(0, 1) -> parent[0] = 1

  Account 1: ["John", "b@m", "c@m"]
    emailToId["b@m"] = 1 (already exists)
    emailToId["c@m"] = 2
    emailToName["c@m"] = "John"
    union(1, 2) -> parent[1] = 2

  Account 2: ["Mary", "d@m"]
    emailToId["d@m"] = 3
    emailToName["d@m"] = "Mary"
    (no union needed, single email)

  Final state:
    emailToId: {a@m:0, b@m:1, c@m:2, d@m:3}
    parent: [1, 2, 2, 3]  (after path compression)

Phase 2: Group by root
  a@m: find(0) = 2 -> components[2] = ["a@m"]
  b@m: find(1) = 2 -> components[2] = ["a@m", "b@m"]
  c@m: find(2) = 2 -> components[2] = ["a@m", "b@m", "c@m"]
  d@m: find(3) = 3 -> components[3] = ["d@m"]

Phase 3: Build result
  Component 2: name = emailToName["a@m"] = "John"
    Sorted: ["John", "a@m", "b@m", "c@m"]

  Component 3: name = emailToName["d@m"] = "Mary"
    Sorted: ["Mary", "d@m"]

Result: [["John", "a@m", "b@m", "c@m"], ["Mary", "d@m"]]
```

## Why Union First Email with All Others?

Within one account, all emails belong to same person.
We could union every pair, but that's O(k^2) for k emails.
Better: union first email with each other email - O(k) unions.

```
Emails: [e1, e2, e3, e4]

Option 1: All pairs
  union(e1,e2), union(e1,e3), union(e1,e4)
  union(e2,e3), union(e2,e4)
  union(e3,e4)
  = 6 unions

Option 2: First with rest
  union(e1,e2), union(e1,e3), union(e1,e4)
  = 3 unions

Both result in all emails connected. Option 2 is simpler.
```

## Complexity Analysis

**Time: O(E * K * alpha(E) + E * log E)**
- E = total unique emails
- K = average emails per account
- Union operations: O(E * alpha(E))
- Sorting: O(E * log E) dominates

**Space: O(E)**
- emailToId map: O(E)
- emailToName map: O(E)
- Union-Find arrays: O(E)
- Components map: O(E)

## Edge Cases

1. **No shared emails**: Each account stays separate
2. **All emails shared**: All accounts merge to one
3. **Chain merging**: A shares with B, B shares with C -> all merge
4. **Same name, different people**: Only merge if emails actually overlap

## Alternative: DFS

```cpp
1. Build graph:
   email -> list of connected emails

2. For each account:
   For i, j in emails: add edge(i, j)

3. DFS to find components:
   For each unvisited email:
     DFS, collect all reachable emails
     That's one merged account
```

Same complexity, but Union-Find is more elegant for this problem.
