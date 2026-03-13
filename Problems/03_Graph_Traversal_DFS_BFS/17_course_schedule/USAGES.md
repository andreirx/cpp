# Real-World Applications - Course Schedule (Cycle Detection)

## Real-World Applications

### Effect Dependency Validation
In **After Effects**, detect circular effect dependencies before rendering.

### Script Dependency Check
Validate ExtendScript/plugin dependencies have no circular imports.

### Asset Link Validation
Detect circular asset references that would cause infinite loops.

### Build Order Determination
Validate that project components can be built in proper order.

---

## Gaming

### Mod Loading Order
Determine if mods can be loaded (no circular dependencies).

### Quest Prerequisites
Validate quest dependency graph has no cycles.

### Tech Tree Validation
Ensure research tree can be completed (no impossible requirements).

### Dialogue State Machine
Verify conversation flows have no infinite loops.

---

## Browser Technology

### Module Bundling
Detect circular imports in JavaScript modules.

### CSS Dependency Analysis
Validate @import chains have no cycles.

### Component Rendering
Check for circular component dependencies in React/Vue.

### Service Worker Dependencies
Validate caching strategy dependencies.

---

## System Libraries

### Package Management
Detect circular dependencies in npm, pip, cargo, etc.

### Header Include Guard Validation
Check for circular #include dependencies.

### Dynamic Library Loading
Validate shared library dependencies.

### Makefile Targets
Ensure build targets can be satisfied.

---

## Compiler Design

### Type Checking
Detect circular type definitions.

### Macro Expansion
Prevent infinite macro recursion.

### Inheritance Validation
Check for circular inheritance chains.

---

## Database Systems

### Foreign Key Validation
Detect circular foreign key dependencies.

### Trigger Validation
Ensure triggers don't form infinite loops.

### View Dependencies
Validate view definitions have no cycles.

---

## DevOps/CI-CD

### Pipeline Validation
Ensure CI/CD stages can be executed in order.

### Service Mesh
Validate service dependencies for startup order.

### Container Orchestration
Check container dependencies form valid DAG.

---

## Why This Matters

This is the **topological sort feasibility** problem:
- **Cycle detection in directed graphs**: Core computer science concept
- **DFS with three states**: White/gray/black for cycle detection
- **Kahn's algorithm alternative**: BFS with in-degree tracking
- **O(V+E) complexity**: Linear in graph size
- **Foundation for scheduling**: Many real systems need dependency ordering

