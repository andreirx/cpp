# Real-World Applications - Subsets

## Feature Flag Systems

### Feature Combinations Testing
Software has n feature flags. Need to test all 2^n combinations to find conflicts or bugs. Subset enumeration is fundamental to combinatorial testing.

### A/B Testing Configurations
Generate all possible combinations of features to test with user groups.

---

## Database and Query Systems

### Index Selection
Given n possible indexes, find the best subset that optimizes query performance under storage constraints.

### Column Selection
Data warehouse queries select subsets of columns. Query optimizer enumerates relevant subsets.

---

## Machine Learning

### Feature Selection
Given n features, find the optimal subset for model training. Exhaustive search examines all 2^n subsets.

### Ensemble Methods
Combine predictions from subsets of models. Need to enumerate which models to include.

### Hyperparameter Combinations
Binary hyperparameters (enable/disable) create subset enumeration space.

---

## Distributed Systems

### Replica Selection
For a request, which subset of n replicas should handle it? Enumerate possibilities for load balancing analysis.

### Failure Mode Analysis
Analyze system behavior when various subsets of components fail.

---

## Combinatorial Optimization

### Knapsack Problem
Select subset of items maximizing value under weight constraint. Brute force examines all subsets.

### Set Cover
Find minimum subset of sets that cover all elements.

### Traveling Salesman Subproblems
Dynamic programming solutions use subset enumeration (Held-Karp algorithm).

---

## Security

### Access Control Analysis
Given n permissions, analyze all possible permission combinations for security audit.

### Attack Surface Enumeration
Enumerate subsets of open ports/services for vulnerability assessment.

---

## UI/UX

### Menu/Filter Combinations
E-commerce filters: enumerate all combinations of selected categories.

### Component Visibility
Dashboard with n widgets - enumerate display combinations.

---

## Bioinformatics

### Gene Set Analysis
Analyze subsets of genes for pathway associations.

### Drug Combination Studies
Enumerate drug subsets for interaction testing.

---

## Why This Matters

The subset pattern teaches:

1. **Binary Decisions**: Each element is either in or out
2. **Exponential Growth**: 2^n grows fast - pruning becomes critical
3. **Bit Manipulation**: Natural mapping between integers and subsets
4. **Foundation for Constraints**: Adding constraints (size, sum) leads to combinations/knapsack

This is essential for:
- Dynamic programming on subsets (bitmask DP)
- Constraint satisfaction
- Optimization problems
- Enumeration algorithms
