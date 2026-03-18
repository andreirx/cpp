# Real-World Applications - Word Break II

## Natural Language Processing

### Tokenization
Breaking unsegmented text into words (Chinese/Japanese text processing).

### Query Parsing
Interpreting search queries with multiple valid word boundaries.

### Spell Correction
Finding all valid word combinations for run-together text.

### Named Entity Recognition
Segmenting compound names into component words.

---

## Compilers and Interpreters

### Lexical Analysis
Tokenizing source code where boundaries are ambiguous.

### Symbol Resolution
Breaking concatenated identifiers into component words.

### Macro Expansion
Finding all valid macro substitutions in preprocessor.

---

## Bioinformatics

### DNA Sequence Analysis
Segmenting sequences into known codons or motifs.

### Protein Folding
Breaking amino acid chains into functional domains.

### Gene Annotation
Identifying all valid gene boundaries in genomic data.

---

## Data Entry Systems

### Auto-Complete
Suggesting all valid completions for partial input.

### OCR Post-Processing
Recovering word boundaries after character recognition.

### Keyboard Prediction
Generating all valid word sequences from gesture input.

---

## Information Retrieval

### Query Expansion
Finding all interpretations of multi-word queries.

### Document Indexing
Identifying compound word decompositions.

### Hashtag Parsing
Breaking #hashtagslikethis into individual words.

---

## Gaming

### Word Puzzles
Finding all valid word formations in letter grids.

### Name Generation
Creating compound names from word dictionaries.

### Dialogue Systems
Parsing player input with ambiguous word boundaries.

---

## Security

### Password Analysis
Decomposing passwords into dictionary words.

### Domain Squatting Detection
Identifying intentional typo variations of brand names.

---

## Why This Matters

This pattern demonstrates **enumeration with memoization**:
- **DP for efficiency**: Avoid recomputing same suffixes
- **Backtracking for completeness**: Generate all valid solutions
- **String processing**: Practical text segmentation
- **Output size awareness**: Handle exponential outputs gracefully
- **Foundation for NLP**: Core technique in text processing
