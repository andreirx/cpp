# Real-World Applications - Number of Islands

## Real-World Applications

### Object Detection
In **Photoshop**, count distinct connected regions of similar color for selection tools.

### Layer Grouping
Identify separate layer clusters that could be auto-grouped.

### Image Segmentation
In **Lightroom**, count distinct subject regions for masking.

### Asset Organization
Count separate clusters of related files in Creative Cloud.

---

## Gaming

### Map Generation
Count separate landmasses in procedurally generated worlds.

### Pathfinding Zones
Identify disconnected navigation regions.

### Territory Control
Count separate controlled regions in strategy games.

### Collision Detection
Identify connected groups of physics objects.

---

## Browser Technology

### DOM Analysis
Count separate component trees in a document.

### Network Visualization
Identify disconnected subgraphs in network diagrams.

### Accessibility Audit
Count separate focus regions on a page.

### Layout Analysis
Identify disconnected content blocks.

---

## System Libraries

### Memory Analysis
Count separate allocated regions in memory maps.

### File System
Identify disconnected directory trees (e.g., after corruption).

### Process Groups
Count separate process clusters sharing resources.

### Network Topology
Identify disconnected network segments.

---

## Image Processing

### Medical Imaging
Count separate tumors or lesions in scans.

### Satellite Imagery
Count lakes, forests, or urban areas.

### Document Analysis
Count separate text regions in scanned documents.

### Quality Control
Count defects in manufacturing images.

---

## Data Analysis

### Clustering
Count natural clusters in 2D data visualization.

### Social Networks
Identify separate communities or cliques.

### Geographic Analysis
Count separate flood zones or fire regions.

---

## Circuit Design

### PCB Analysis
Count separate copper regions on circuit boards.

### Chip Design
Identify disconnected circuit elements.

---

## Why This Matters

This is the **canonical connected component counting** problem:
- **BFS/DFS traversal**: Explore and mark connected regions
- **In-place marking**: Modify grid to track visited cells
- **4-directional exploration**: Standard grid traversal pattern
- **O(m×n) time**: Visit each cell once
- **Foundation for flood fill**: Same algorithm, different application

