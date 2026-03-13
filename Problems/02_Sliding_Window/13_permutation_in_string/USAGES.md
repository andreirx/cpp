# Real-World Applications - Permutation in String

## Real-World Applications

### Font Subset Matching
Check if a text segment contains all required glyphs (in any order) for font subsetting.

### Asset Tag Search
In **Bridge**, find files tagged with all required keywords (order doesn't matter).

### Color Palette Validation
Verify a design contains all required brand colors in some region.

### Layer Component Detection
Check if a layer group contains all required element types.

---

## Gaming

### Inventory Crafting
Check if player's inventory window contains all items for a recipe.

### Puzzle Validation
Verify player's letter tiles can form a required word.

### Achievement Conditions
Check if recent actions contain all required types for an achievement.

### Card Game Hands
Detect if a card sequence contains a required combination.

---

## Browser Technology

### Form Validation
Check if password contains all required character types.

### URL Pattern Matching
Verify URL parameters contain all required keys.

### Search Query Matching
Find documents containing all search terms in some window.

### Cookie Validation
Check if session has all required permission tokens.

---

## System Libraries

### File Signature Detection
Check if file header contains all magic bytes for format detection.

### Process Validation
Verify system has all required services running.

### Memory Pattern Matching
Find memory regions containing all target byte sequences.

### Configuration Validation
Check if config file contains all required keys.

---

## Security

### Password Policy
Verify password contains required character classes (upper, lower, digit, symbol).

### Access Control
Check if user has all required permissions for an action.

### Audit Logging
Find log windows containing all event types for compliance.

---

## Bioinformatics

### Primer Detection
Find DNA regions containing all nucleotides of a primer.

### Motif Search
Identify protein sequences containing all required amino acids.

---

## Text Processing

### Anagram Search
Find all positions where an anagram of the pattern appears.

### Plagiarism Detection
Check if text contains rearranged phrases from source.

---

## Why This Matters

This problem combines **sliding window with frequency matching**:
- **Fixed window size**: Window equals pattern length
- **Character count comparison**: Hash maps for frequency matching
- **Efficient updates**: Add/remove single character per slide
- **Early termination**: Stop when match found
- **O(n) time**: Despite comparing character frequencies

