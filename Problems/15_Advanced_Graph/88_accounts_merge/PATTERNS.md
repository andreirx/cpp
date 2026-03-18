# Patterns to Recognize - Accounts Merge

## Pattern Category
**Union-Find with String Mapping** / Connected Components with Non-Integer Keys

## Recognition Triggers

1. **"Merge based on common element"** - Union-Find
2. **"Same X belongs together"** - Connected components
3. **"Group by shared property"** - Union-Find or graph traversal
4. **"String-keyed grouping"** - Need hash map + Union-Find

## Problem Decomposition

1. **String to Integer mapping**: Map emails to IDs
2. **Union-Find on IDs**: Group related emails
3. **Collect by component**: Group emails with same root
4. **Build result**: Name + sorted emails per component

## Algorithm Steps

```cpp
1. Assign unique ID to each email
   emailToId["john@mail.com"] = 0
   emailToId["john2@mail.com"] = 1
   ...

2. Track email -> owner name
   emailToName["john@mail.com"] = "John"

3. Union emails within same account
   For account ["John", "a@mail", "b@mail", "c@mail"]:
     union(id[a@mail], id[b@mail])
     union(id[a@mail], id[c@mail])

4. Group emails by root
   For each email:
     root = find(id[email])
     components[root].push_back(email)

5. Build result
   For each component:
     name = emailToName[any email in component]
     sort emails
     result.push_back({name, sorted_emails...})
```

## Why Union First Email with Others

```cpp
// Within one account, all emails belong together
// Union first email with all others

string firstEmail = account[1];  // account[0] is name
for (int i = 2; i < account.size(); i++) {
    unite(emailToId[firstEmail], emailToId[account[i]]);
}
```

This creates a star structure: first email is hub.
Any email in account can reach any other via first email.

## How Transitive Merging Works

If account A shares an email with B, and B shares an email with C, all three accounts
are the same person — even though A and C share nothing directly.

Union-Find handles this through find(). After unioning A's emails with B's, and B's with
C's, find() on any email from A, B, or C returns the same root. The transitive closure
(A~B and B~C implies A~C) is computed incrementally by the chain of parent pointers.

No explicit graph traversal needed. No DFS. The find() path compression collapses the
chains so all connected emails point to the same root.

## Why Union-Find Over DFS

Both work, but Union-Find is cleaner here:
- Emails naturally pair up (same account = connected)
- Don't need full adjacency list
- Incremental union as we process accounts
- Transitive merging is automatic (see above)

DFS approach would require:
- Build graph of email connections first
- Then traverse to find components
- More memory for adjacency list

## Time & Space

| Phase | Time | Space |
|-------|------|-------|
| Build ID map | O(sum of emails) | O(emails) |
| Union operations | O(E * alpha(E)) | O(E) |
| Group by root | O(E * alpha(E)) | O(E) |
| Sort each group | O(E log E) | O(1) |
| **Total** | **O(E log E)** | **O(E)** |

Where E = total number of emails across all accounts.

## Common Mistakes

1. **Using account index as ID**: Different accounts can have same email
2. **Forgetting name mapping**: Need to track which name owns each email
3. **Not sorting output**: Problem requires sorted emails
4. **Wrong union**: Should union emails, not accounts

## Data Structures Needed

```cpp
unordered_map<string, int> emailToId;    // Email -> unique ID
unordered_map<string, string> emailToName; // Email -> owner name
vector<int> parent;  // Union-Find parent array
vector<int> rank_;   // Union-Find rank array
```

## Alternative: DFS Approach

```cpp
1. Build graph: email -> set of connected emails
   For each account:
     For each pair of emails: add edge

2. DFS to find components
   visited set
   For each email:
     if not visited: DFS, collect component

3. Build result from components
```

This is equivalent but uses more memory for explicit edges.

## Related Problems

- Number of Connected Components
- Friend Circles / Number of Provinces
- Redundant Connection
- Sentence Similarity II

## Interview Tips

- Recognize this as connectivity problem
- Choose Union-Find for elegance
- Explain the string-to-ID mapping clearly
- Don't forget the sorted output requirement
