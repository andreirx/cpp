# Longest Word in Dictionary - Solution

## The Core Insight

A word W of length m can be "built one character at a time" if and only if:
- W[0:1] is in dictionary
- W[0:2] is in dictionary
- ...
- W[0:m] (the word itself) is in dictionary

In a Trie, this means: every node on the path from root to W must have `isEndOfWord = true`.

### Why This Property is Natural in a Trie

In a hash set, checking "do all prefixes exist?" requires m separate lookups — extract
each prefix W[0:1], W[0:2], ..., W[0:m] and check if it's in the set. Total: O(m^2) due
to substring creation.

In a Trie, the path from root to any node IS the sequence of all prefixes. Walking from
root to the node for "world" passes through nodes for "w", "wo", "wor", "worl", "world".
Checking whether each is a dictionary word is a single boolean check (isEndOfWord) at each
node — O(m) total, no substring creation.

This is why the Trie is the natural data structure for this problem: the "all prefixes
must be words" constraint maps directly to "all nodes on the path must have isEndOfWord
= true," which is just a path property in the tree.

For a full explanation of how Tries work under the hood (node structure, array children,
memory layout, O(m) operations), see problem 109 (Add and Search Word).

## Approach: Trie + BFS

### Why BFS Over DFS?

BFS explores level by level, so:
1. Longer words are found later
2. Within each level, we explore 'a' to 'z' order (lexicographical)
3. The last word found is the answer (longest, and if tied, lexicographically smallest due to order we're keeping)

Actually, we need to track the best word. DFS or BFS both work, but the key is:
- Only follow edges where the child node is a word end
- Keep the longest (or lexicographically smallest if tied)

### Algorithm Steps

```
1. Build Trie from all words, marking word ends
2. BFS/DFS starting from root
3. For each node, only explore children that are word ends
4. Track the longest word found
5. If tie in length, keep lexicographically smaller
```

### Why This Constraint Works

If we're at node for "wor" and want to go to "worl":
- The child 'l' must exist AND be marked as word end
- This means "worl" is in the dictionary
- So "world" can use "worl" as its (m-1) prefix

## Walkthrough Example

```
words = ["w","wo","wor","worl","world"]

Trie after insertion:
root
└── w* (isEnd=true)
    └── o* (isEnd=true)
        └── r* (isEnd=true)
            └── l* (isEnd=true)
                └── d* (isEnd=true)

BFS from root:
Level 0: root (no word yet)
Level 1: 'w' is word end → candidate "w"
Level 2: 'wo' is word end → candidate "wo"
Level 3: 'wor' is word end → candidate "wor"
Level 4: 'worl' is word end → candidate "worl"
Level 5: 'world' is word end → candidate "world"

Answer: "world" (longest that can be built)
```

## Example 2: Lexicographical Tie

```
words = ["a","banana","app","appl","ap","apply","apple"]

Relevant Trie paths:
root
├── a*
│   └── p*
│       └── p*
│           └── l*
│               ├── e* (apple)
│               └── y* (apply)

Both "apple" and "apply" are length 5.
BFS explores 'e' before 'y' (alphabetical).
So "apple" is found first at that level.
We keep the first one found (or smallest lexicographically).

Answer: "apple"
```

## Complexity Analysis

**Time:** O(N × M)
- Building Trie: O(total characters) = O(N × M)
- BFS: visits each node at most once = O(N × M)

**Space:** O(N × M)
- Trie storage for all words

Where N = number of words, M = max word length

## Edge Cases

1. **No valid word**: Return ""
2. **Single character words**: "a" can always be built (just itself)
3. **All words valid**: Return the longest one
4. **Multiple same-length answers**: Return lexicographically smallest
