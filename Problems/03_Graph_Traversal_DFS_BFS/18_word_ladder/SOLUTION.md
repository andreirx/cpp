# Word Ladder - Solution

## The Core Insight

Model as a **graph** where each word is a node, and edges connect words differing by exactly one letter. Find **shortest path** from beginWord to endWord → BFS.

## Why BFS, Not DFS?

BFS explores level by level, guaranteeing the first path found is **shortest**. DFS might find a longer path first.

## Approach 1: BFS with Neighbor Generation

### Why Generate Neighbors?

For each position, try all 26 letters. If resulting word is in wordList, it's a valid neighbor.

### Algorithm Steps

```
1. wordSet = set(wordList)
2. If endWord not in wordSet: return 0
3. queue = [(beginWord, 1)]  // (word, distance)
4. While queue not empty:
   a. (word, dist) = queue.pop()
   b. If word == endWord: return dist
   c. For each position i in word:
      - For each char c from 'a' to 'z':
        * newWord = word with position i changed to c
        * If newWord in wordSet:
          - wordSet.remove(newWord)  // Mark visited
          - queue.push((newWord, dist + 1))
5. Return 0  // No path found
```

### Walkthrough Example

```
beginWord = "hit", endWord = "cog"
wordList = ["hot","dot","dog","lot","log","cog"]

Level 1: "hit"
  Try h→a,b,c... i→a,b,c... t→a,b,c...
  Found "hot" in set → queue: [("hot", 2)]

Level 2: "hot"
  Found "dot", "lot" → queue: [("dot", 3), ("lot", 3)]

Level 3: "dot"
  Found "dog" → queue: [("lot", 3), ("dog", 4)]
Level 3: "lot"
  Found "log" → queue: [("dog", 4), ("log", 4)]

Level 4: "dog"
  Found "cog" == endWord → return 4... wait, need dist
  Actually "cog" at distance 5

Trace: hit → hot → dot → dog → cog = 5 words
```

## Complexity Analysis

**Time: O(M² × N)**
- N = number of words in wordList
- M = length of each word
- For each word, generate M × 26 neighbors, each taking O(M) to create

**Space: O(M × N)**
- Set storing all words
- Queue can hold O(N) words

## Optimization 1: Pattern-Based Preprocessing

### Idea

Precompute which words match each pattern like "h*t", "*ot", "ho*".

```
wordToPatterns:
  "hot" → ["*ot", "h*t", "ho*"]
  "dot" → ["*ot", "d*t", "do*"]
  "dog" → ["*og", "d*g", "do*"]
  ...

patternToWords:
  "*ot" → ["hot", "dot", "lot"]
  "h*t" → ["hit", "hot"]
  ...
```

Instead of trying 26 characters, look up pattern matches directly.

**Time: O(M² × N)** preprocessing, **O(M × N)** BFS

## Optimization 2: Bidirectional BFS

### Why It's Faster

Search from both ends simultaneously. Meet in the middle.

```
Standard BFS: explores O(b^d) nodes where b=branching, d=depth
Bidirectional: explores O(2 × b^(d/2)) = O(b^(d/2))
```

For d=10 and b=10: 10^10 vs 2×10^5 = huge savings.

### Algorithm

```
1. beginSet = {beginWord}, endSet = {endWord}
2. distance = 1
3. While both sets non-empty:
   a. Expand smaller set (optimization)
   b. For each word in currentSet:
      - For each neighbor:
        * If in otherSet: return distance + 1
        * If valid, add to nextSet
   c. currentSet = nextSet
   d. distance++
4. Return 0
```

## Edge Cases

1. **endWord not in wordList**: Return 0 immediately
2. **beginWord == endWord**: Problem says they're different
3. **No path exists**: Return 0 after BFS exhausts options
4. **beginWord in wordList**: Works fine, just might not use it

## Why Remove from Set (Mark Visited)?

```cpp
wordSet.erase(newWord);  // Remove when added to queue
```

Prevents cycles and revisiting. A word at distance d doesn't need to be explored at distance d+k.

## Common Mistake: Checking endWord at Wrong Time

```cpp
// CORRECT: Check when dequeuing
word = queue.front();
if (word == endWord) return dist;

// WRONG: Check when adding
if (newWord == endWord) return dist + 1;  // Might not be shortest!
```

Actually, checking when adding works too IF done consistently, but checking when dequeuing is clearer and standard for BFS.

## Follow-up: Word Ladder II (Find All Shortest Paths)

Much harder. Requires:
1. BFS to compute distances from endWord to all words
2. DFS/backtracking to reconstruct all paths with correct distances
3. Or: BFS tracking all parent pointers, then backtrack
