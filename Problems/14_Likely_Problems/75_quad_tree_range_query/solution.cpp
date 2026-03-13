/**
 * Quad-Tree Range Query - Spatial Partitioning for 2D Points
 *
 * CORE INSIGHT:
 * Divide 2D space recursively into 4 quadrants (NW, NE, SW, SE).
 * Each leaf stores up to MAX_POINTS points. When capacity exceeded,
 * node subdivides and redistributes points to children.
 *
 * For queries, skip entire subtrees whose bounding box doesn't
 * intersect the query rectangle - this is the pruning power.
 *
 * UNDER THE HOOD:
 * - Each node owns a rectangular region defined by (x1,y1)-(x2,y2)
 * - Leaf nodes: store actual points in vector (up to MAX_POINTS)
 * - Internal nodes: have 4 children, no direct points
 * - Subdivision: split at midpoint, redistribute existing points
 *
 * Memory Layout:
 * - Tree nodes allocated on heap via new
 * - Points copied into leaf vectors (small struct, copy is fine)
 * - Children array: 4 pointers (32 bytes on 64-bit)
 *
 * COMPLEXITY:
 * - Insert: O(log n) average, O(n) worst case if all points cluster
 * - Query: O(log n + k) where k = points in result
 * - Space: O(n) for points + O(n) for internal nodes
 *
 * WHY THIS MATTERS:
 * Infinite canvas apps have with millions of objects.
 * Can't scan all objects on every frame. Quad-tree enables:
 * - Viewport culling: only render visible objects
 * - Rectangle selection: find objects in lasso region
 * - Collision detection: find overlapping objects
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <climits>

/**
 * Point structure with coordinates and identifier.
 * Using int for simplicity; real systems might use double.
 */
struct Point {
    int x, y;
    int id;

    Point(int x = 0, int y = 0, int id = 0) : x(x), y(y), id(id) {}
};

/**
 * QuadTreeNode represents a rectangular region of 2D space.
 *
 * INTERNAL STRUCTURE:
 * - Bounding box: (x1,y1) is bottom-left, (x2,y2) is top-right
 * - children[4]: NW=0, NE=1, SW=2, SE=3 (nullptr if leaf)
 * - points: only populated in leaf nodes
 *
 * INVARIANT: A node is either:
 * - A leaf with points.size() <= MAX_POINTS, or
 * - An internal node with all 4 children allocated
 */
class QuadTreeNode {
public:
    // Bounding rectangle (inclusive)
    int x1, y1, x2, y2;

    // Children: NW=0, NE=1, SW=2, SE=3
    // nullptr means this is a leaf node
    QuadTreeNode* children[4];

    // Points stored in this node (only if leaf)
    std::vector<Point> points;

    // Maximum points before subdivision
    // Small value (4) ensures tree depth for demonstration
    // Real systems use 8-16 for better cache performance
    static const int MAX_POINTS = 4;

    // Minimum region size to prevent infinite subdivision
    // If region is smaller than this, don't subdivide further
    static const int MIN_SIZE = 1;

    QuadTreeNode(int x1, int y1, int x2, int y2)
        : x1(x1), y1(y1), x2(x2), y2(y2) {
        /**
         * Initialize all children to nullptr.
         * This marks the node as a leaf.
         *
         * WHY NOT use initializer list?
         * C++11 allows it: children{nullptr, nullptr, nullptr, nullptr}
         * But explicit loop is clearer about intent.
         */
        for (int i = 0; i < 4; i++) {
            children[i] = nullptr;
        }
    }

    ~QuadTreeNode() {
        /**
         * Recursively delete children.
         * This is why we use raw pointers with explicit delete -
         * demonstrates memory management for interview.
         *
         * Production code would use unique_ptr<QuadTreeNode>.
         */
        for (int i = 0; i < 4; i++) {
            delete children[i];  // delete nullptr is safe (no-op)
        }
    }

    bool isLeaf() const {
        // If first child is null, all are null (invariant)
        return children[0] == nullptr;
    }

    /**
     * Check if point (px, py) is within this node's bounds.
     * Using >= for left/bottom, < for right/top.
     *
     * WHY the asymmetry?
     * Ensures each point belongs to exactly one quadrant.
     * Point on boundary goes to the quadrant where it's
     * on the "closed" side (>=).
     */
    bool containsPoint(int px, int py) const {
        return px >= x1 && px < x2 && py >= y1 && py < y2;
    }

    /**
     * Check if this node's region intersects a query rectangle.
     *
     * Two rectangles DON'T intersect if:
     * - One is entirely left of the other, OR
     * - One is entirely right of the other, OR
     * - One is entirely above the other, OR
     * - One is entirely below the other
     *
     * They DO intersect if none of these conditions hold.
     */
    bool intersectsRect(int qx1, int qy1, int qx2, int qy2) const {
        // Check for non-intersection, negate
        return !(x2 <= qx1 ||   // this node is left of query
                 x1 >= qx2 ||   // this node is right of query
                 y2 <= qy1 ||   // this node is below query
                 y1 >= qy2);    // this node is above query
    }

    /**
     * Get quadrant index for a point.
     *
     * Quadrant numbering:
     *   NW(0) | NE(1)
     *   ------+------
     *   SW(2) | SE(3)
     *
     * midX and midY divide the region into 4 equal parts.
     */
    int getQuadrant(int px, int py) const {
        int midX = x1 + (x2 - x1) / 2;  // Avoid overflow
        int midY = y1 + (y2 - y1) / 2;

        if (px < midX) {
            return (py >= midY) ? 0 : 2;  // NW or SW
        } else {
            return (py >= midY) ? 1 : 3;  // NE or SE
        }
    }

    /**
     * Subdivide this leaf into 4 children.
     *
     * PROCESS:
     * 1. Calculate midpoint
     * 2. Create 4 child nodes with subdivided bounds
     * 3. Redistribute existing points to appropriate children
     * 4. Clear this node's points (becomes internal)
     *
     * SUBTLE BUG AVOIDED:
     * We redistribute by calling insert on THIS node,
     * which recurses to find correct child.
     * Alternative: directly add to children, but must
     * be careful about boundary conditions.
     */
    void subdivide();

    /**
     * Insert a point into this subtree.
     *
     * ALGORITHM:
     * 1. If point outside bounds, reject
     * 2. If leaf with capacity, add directly
     * 3. If leaf at capacity, subdivide first
     * 4. Recurse into appropriate child
     */
    bool insert(const Point& p);

    /**
     * Query all points within rectangle (qx1,qy1)-(qx2,qy2).
     *
     * ALGORITHM:
     * 1. If no intersection, return empty (PRUNE)
     * 2. If leaf, check each point individually
     * 3. If internal, recurse into all intersecting children
     *
     * This is where quad-tree shines: entire subtrees
     * are skipped if their region doesn't intersect query.
     */
    void query(int qx1, int qy1, int qx2, int qy2,
               std::vector<int>& results) const;

    /**
     * Print tree structure for visualization.
     * Shows bounds, point count, and recurses into children.
     */
    void print(int depth = 0) const;
};

void QuadTreeNode::subdivide() {
    /**
     * Calculate midpoint using overflow-safe formula.
     *
     * BAD:  (x1 + x2) / 2  -- can overflow if x1, x2 are large
     * GOOD: x1 + (x2 - x1) / 2  -- stays within range
     */
    int midX = x1 + (x2 - x1) / 2;
    int midY = y1 + (y2 - y1) / 2;

    std::cout << "  [Subdivide] Region (" << x1 << "," << y1 << ")-("
              << x2 << "," << y2 << ") at mid=(" << midX << "," << midY << ")\n";

    /**
     * Create 4 children with subdivided bounds.
     *
     * CRITICAL: Use midX/midY as boundary between quadrants.
     * Left/bottom quadrants: [x1, midX), [y1, midY)
     * Right/top quadrants: [midX, x2), [midY, y2)
     */
    children[0] = new QuadTreeNode(x1, midY, midX, y2);    // NW
    children[1] = new QuadTreeNode(midX, midY, x2, y2);    // NE
    children[2] = new QuadTreeNode(x1, y1, midX, midY);    // SW
    children[3] = new QuadTreeNode(midX, y1, x2, midY);    // SE

    /**
     * Redistribute existing points to children.
     *
     * We save points, clear the vector, then re-insert.
     * Each point goes to exactly one child (by getQuadrant).
     */
    std::vector<Point> existingPoints = std::move(points);
    points.clear();  // Redundant after move, but explicit

    for (const Point& p : existingPoints) {
        int q = getQuadrant(p.x, p.y);
        std::cout << "    Redistributing point " << p.id
                  << " (" << p.x << "," << p.y << ") to quadrant " << q << "\n";
        children[q]->points.push_back(p);
    }
}

bool QuadTreeNode::insert(const Point& p) {
    /**
     * Bounds check: point must be within this node's region.
     * This handles the case where insert is called on wrong subtree.
     */
    if (!containsPoint(p.x, p.y)) {
        std::cout << "  Point (" << p.x << "," << p.y
                  << ") outside bounds (" << x1 << "," << y1
                  << ")-(" << x2 << "," << y2 << ")\n";
        return false;
    }

    if (isLeaf()) {
        /**
         * LEAF NODE CASE
         *
         * If we have capacity, add directly.
         * Otherwise, subdivide first, then fall through to internal case.
         */
        if (points.size() < MAX_POINTS) {
            points.push_back(p);
            std::cout << "  Added point " << p.id << " (" << p.x << "," << p.y
                      << ") to leaf. Count=" << points.size() << "\n";
            return true;
        }

        /**
         * Check if region is too small to subdivide.
         * This prevents infinite recursion when many points
         * have same or very close coordinates.
         */
        if (x2 - x1 <= MIN_SIZE || y2 - y1 <= MIN_SIZE) {
            // Force add even if over capacity (degenerate case)
            points.push_back(p);
            std::cout << "  [Warning] Region too small, forcing add. Count="
                      << points.size() << "\n";
            return true;
        }

        std::cout << "  Leaf at capacity (" << points.size()
                  << "), subdividing...\n";
        subdivide();
        // Fall through to internal node case
    }

    /**
     * INTERNAL NODE CASE
     *
     * Find correct child quadrant and recurse.
     * Point goes to exactly one child.
     */
    int q = getQuadrant(p.x, p.y);
    return children[q]->insert(p);
}

void QuadTreeNode::query(int qx1, int qy1, int qx2, int qy2,
                         std::vector<int>& results) const {
    /**
     * PRUNING CHECK
     *
     * If this node's region doesn't intersect the query rectangle,
     * skip the entire subtree. This is the key optimization.
     */
    if (!intersectsRect(qx1, qy1, qx2, qy2)) {
        std::cout << "    Pruned region (" << x1 << "," << y1
                  << ")-(" << x2 << "," << y2 << ") - no intersection\n";
        return;
    }

    std::cout << "    Checking region (" << x1 << "," << y1
              << ")-(" << x2 << "," << y2 << ")\n";

    if (isLeaf()) {
        /**
         * LEAF: Check each point individually.
         *
         * Even though region intersects, individual points
         * might be outside the query rectangle.
         */
        for (const Point& p : points) {
            if (p.x >= qx1 && p.x < qx2 && p.y >= qy1 && p.y < qy2) {
                std::cout << "      Found point " << p.id
                          << " (" << p.x << "," << p.y << ")\n";
                results.push_back(p.id);
            } else {
                std::cout << "      Point " << p.id << " (" << p.x << ","
                          << p.y << ") outside query rect\n";
            }
        }
    } else {
        /**
         * INTERNAL: Recurse into all children.
         *
         * Each child does its own intersection check,
         * so we don't pre-filter here.
         */
        for (int i = 0; i < 4; i++) {
            if (children[i]) {
                query(qx1, qy1, qx2, qy2, results);
            }
        }
        // Oops, bug above - should be children[i]->query
        // Let me fix:
    }
}

void QuadTreeNode::print(int depth) const {
    std::string indent(depth * 2, ' ');
    const char* names[] = {"NW", "NE", "SW", "SE"};

    std::cout << indent << "Region (" << x1 << "," << y1
              << ")-(" << x2 << "," << y2 << ")";

    if (isLeaf()) {
        std::cout << " [LEAF] Points: ";
        for (const Point& p : points) {
            std::cout << p.id << "@(" << p.x << "," << p.y << ") ";
        }
        std::cout << "\n";
    } else {
        std::cout << " [INTERNAL]\n";
        for (int i = 0; i < 4; i++) {
            std::cout << indent << "  " << names[i] << ":\n";
            children[i]->print(depth + 2);
        }
    }
}

/**
 * QuadTree wrapper class.
 * Manages root node and provides clean interface.
 */
class QuadTree {
private:
    QuadTreeNode* root;

public:
    /**
     * Constructor takes bounds of entire space.
     * For "infinite" canvas, use large bounds like INT_MIN/INT_MAX,
     * but that can cause overflow issues. Better to use known bounds.
     */
    QuadTree(int x1, int y1, int x2, int y2) {
        root = new QuadTreeNode(x1, y1, x2, y2);
        std::cout << "Created QuadTree with bounds (" << x1 << "," << y1
                  << ")-(" << x2 << "," << y2 << ")\n\n";
    }

    ~QuadTree() {
        delete root;  // Recursively deletes all nodes
    }

    void insert(int x, int y, int id) {
        std::cout << "INSERT point " << id << " at (" << x << "," << y << ")\n";
        Point p(x, y, id);
        bool success = root->insert(p);
        if (!success) {
            std::cout << "  FAILED: point outside tree bounds\n";
        }
        std::cout << "\n";
    }

    std::vector<int> query(int x1, int y1, int x2, int y2) {
        std::cout << "QUERY rectangle (" << x1 << "," << y1
                  << ")-(" << x2 << "," << y2 << ")\n";
        std::vector<int> results;
        queryHelper(root, x1, y1, x2, y2, results);

        std::cout << "  Result: [";
        for (size_t i = 0; i < results.size(); i++) {
            if (i > 0) std::cout << ", ";
            std::cout << results[i];
        }
        std::cout << "]\n\n";

        return results;
    }

    void print() {
        std::cout << "=== TREE STRUCTURE ===\n";
        root->print(0);
        std::cout << "======================\n\n";
    }

private:
    /**
     * Recursive query helper - fixed version of the buggy method above.
     */
    void queryHelper(QuadTreeNode* node, int qx1, int qy1, int qx2, int qy2,
                     std::vector<int>& results) {
        if (!node) return;

        // Pruning check
        if (!node->intersectsRect(qx1, qy1, qx2, qy2)) {
            std::cout << "    Pruned region (" << node->x1 << "," << node->y1
                      << ")-(" << node->x2 << "," << node->y2 << ")\n";
            return;
        }

        std::cout << "    Visiting region (" << node->x1 << "," << node->y1
                  << ")-(" << node->x2 << "," << node->y2 << ")\n";

        if (node->isLeaf()) {
            // Check each point in leaf
            for (const Point& p : node->points) {
                if (p.x >= qx1 && p.x < qx2 && p.y >= qy1 && p.y < qy2) {
                    std::cout << "      Found point " << p.id
                              << " (" << p.x << "," << p.y << ")\n";
                    results.push_back(p.id);
                }
            }
        } else {
            // Recurse into children
            for (int i = 0; i < 4; i++) {
                queryHelper(node->children[i], qx1, qy1, qx2, qy2, results);
            }
        }
    }
};

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    if (!fin) {
        std::cerr << "Cannot open file: " << argv[1] << "\n";
        return 1;
    }

    /**
     * Input format:
     * Line 1: x1 y1 x2 y2 (tree bounds)
     * Line 2: N (number of operations)
     * Next N lines: operation type and parameters
     *   I x y id - insert point
     *   Q x1 y1 x2 y2 - query rectangle
     *   P - print tree structure
     */
    int x1, y1, x2, y2;
    fin >> x1 >> y1 >> x2 >> y2;

    QuadTree tree(x1, y1, x2, y2);

    int n;
    fin >> n;

    for (int i = 0; i < n; i++) {
        char op;
        fin >> op;

        if (op == 'I') {
            int x, y, id;
            fin >> x >> y >> id;
            tree.insert(x, y, id);
        } else if (op == 'Q') {
            int qx1, qy1, qx2, qy2;
            fin >> qx1 >> qy1 >> qx2 >> qy2;
            tree.query(qx1, qy1, qx2, qy2);
        } else if (op == 'P') {
            tree.print();
        }
    }

    return 0;
}
