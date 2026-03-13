# Real-World Applications - Longest Common Subsequence

## Real-World Applications

### Version Comparison
In **Photoshop/Illustrator**, find common elements between document versions.

### Timeline Alignment
In **Premiere**, find common keyframes between sequences.

### Asset Matching
Find shared content between projects.

### Diff Visualization
Core algorithm for showing document changes.

---

## Gaming

### Replay Comparison
Find common action sequences between playthroughs.

### Achievement Tracking
Find common progression paths between players.

### Level Comparison
Identify shared elements between level versions.

### AI Learning
Find common successful strategies.

---

## Browser Technology

### DOM Diffing
Core algorithm for React/Vue virtual DOM reconciliation.

### History Comparison
Find common browsing patterns.

### Code Review
Highlight changes in version comparison.

### Form Validation
Compare input sequences.

---

## System Libraries

### Diff Utilities
Core of `diff` command and git diff.

### File Synchronization
rsync and similar tools use LCS concepts.

### Patch Generation
Create minimal change sets.

### Merge Algorithms
3-way merge uses LCS.

---

## Bioinformatics

### DNA Sequence Alignment
Core of BLAST and sequence comparison.

### Protein Comparison
Find conserved amino acid sequences.

### Evolutionary Analysis
Measure genetic similarity.

### Drug Discovery
Compare molecular structures.

---

## Natural Language Processing

### Plagiarism Detection
Find copied text sequences.

### Machine Translation
Align parallel corpora.

### Spell Checking
Find common subsequences with dictionary.

---

## Version Control

### Git Merge
Core of diff3 algorithm.

### Conflict Resolution
Identify conflicting regions.

### Blame/Annotate
Track line origins.

---

## Why This Matters

This is the **fundamental string comparison DP**:
- **2D table**: dp[i][j] = LCS of first i chars and first j chars
- **Match/no-match recurrence**: Match extends, no-match takes max
- **O(mn) time and space**: Can optimize to O(min(m,n)) space
- **Foundation for edit distance**: LCS relates to Levenshtein distance
- **Industry standard**: Used in every diff tool, VCS, and sequence aligner

