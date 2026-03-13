/*******************************************************************************
 * PROBLEM 70: Design File System
 *
 * CORE INSIGHT:
 * Model the file system as a TRIE (prefix tree) where each node represents a
 * path component (directory or file). Paths like "/a/b/c" traverse the trie
 * from root through nodes "a", "b", "c".
 *
 * THE TRIE STRUCTURE FOR PATHS:
 *           (root)
 *           /    \
 *         "a"    "x"
 *         /        \
 *       "b"        "y"
 *       /
 *     "c" [FILE]
 *
 * Path "/a/b/c" = root -> "a" -> "b" -> "c"
 * Path "/x/y" = root -> "x" -> "y"
 *
 * Each node contains:
 * - isFile: Boolean indicating if this path is a file
 * - content: File content (empty string for directories)
 * - children: Map from name to child node
 *
 * UNDER THE HOOD - Why Trie for File Systems:
 *
 * 1. Natural hierarchy: Trie mirrors the path hierarchy directly
 * 2. Prefix sharing: Common prefixes share nodes, saving space
 * 3. O(depth) operations: Path with d components takes O(d) to traverse
 * 4. Efficient ls: Just iterate over children map
 *
 * Alternative: Flat hashmap path->content
 * - O(1) lookup, but ls() requires scanning ALL paths
 * - No hierarchy, harder to implement mkdir creating parents
 *
 * OPERATIONS:
 *
 * mkdir(path):
 * - Parse path into components
 * - Traverse trie, creating nodes as needed
 * - O(d) where d = path depth
 *
 * addContentToFile(path, content):
 * - Traverse to path (creating nodes if needed)
 * - Mark node as file, append content
 * - O(d + len(content))
 *
 * readContentFromFile(path):
 * - Traverse to path
 * - Return content string
 * - O(d + len(content))
 *
 * ls(path):
 * - If path is file: return [filename]
 * - If path is directory: return sorted list of children names
 * - O(d + k log k) where k = number of children (sorting)
 *
 * PATH PARSING:
 * "/a/b/c" -> ["a", "b", "c"]
 * "/" -> []
 *
 * Split by '/', filter empty strings (handles leading and trailing slashes).
 *
 * WHY std::map FOR CHILDREN:
 * - ls() returns sorted order: map keys are sorted
 * - O(log k) child lookup, O(k) iteration
 * - Alternative: unordered_map O(1) lookup, but need O(k log k) sort for ls
 *
 * COMPLEXITY:
 * - mkdir: O(d) where d = path depth
 * - addContentToFile: O(d + content length)
 * - readContentFromFile: O(d + content length)
 * - ls: O(d + k log k) where k = children count
 * - Space: O(total path components + total content)
 *
 * MEMORY MANAGEMENT:
 * Using raw pointers with manual new/delete. Destructor recursively deletes
 * children. In production, use std::unique_ptr for automatic cleanup.
 *
 ******************************************************************************/

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <map>
#include <vector>
#include <algorithm>

struct FSNode {
    bool isFile = false;
    std::string content;
    // Sorted map: name -> child node
    // Sorted for ls() to return alphabetical order
    std::map<std::string, FSNode*> children;

    ~FSNode() {
        // Recursively delete all children
        for (auto& p : children) {
            delete p.second;
        }
    }
};

class FileSystem {
    FSNode* root;

    // Parse "/a/b/c" into ["a", "b", "c"]
    // "/" returns empty vector
    std::vector<std::string> parsePath(const std::string& path) {
        std::vector<std::string> parts;
        std::stringstream ss(path);
        std::string part;
        while (std::getline(ss, part, '/')) {
            if (!part.empty()) {
                parts.push_back(part);
            }
        }
        return parts;
    }

    // Traverse trie following path, optionally creating nodes
    FSNode* traverse(const std::string& path, bool create = false) {
        FSNode* node = root;
        for (const auto& part : parsePath(path)) {
            if (node->children.find(part) == node->children.end()) {
                if (create) {
                    node->children[part] = new FSNode();
                    std::cout << "  Created node: " << part << "\n";
                } else {
                    return nullptr;
                }
            }
            node = node->children[part];
        }
        return node;
    }

    void printTree(FSNode* node, const std::string& prefix, const std::string& name) {
        if (node->isFile) {
            std::cout << prefix << name << " [FILE: \"" << node->content << "\"]\n";
        } else {
            std::cout << prefix << name << "/\n";
            for (auto& p : node->children) {
                printTree(p.second, prefix + "  ", p.first);
            }
        }
    }

public:
    FileSystem() : root(new FSNode()) {
        std::cout << "Created FileSystem\n\n";
    }

    ~FileSystem() {
        delete root;
    }

    void mkdir(const std::string& path) {
        std::cout << "MKDIR(" << path << ")\n";
        traverse(path, true);  // Create nodes along path
        printState();
    }

    void addContentToFile(const std::string& filePath, const std::string& content) {
        std::cout << "ADD_CONTENT(" << filePath << ", \"" << content << "\")\n";
        FSNode* node = traverse(filePath, true);  // Create path if needed
        node->isFile = true;
        node->content += content;  // Append to existing content
        std::cout << "  File content now: \"" << node->content << "\"\n";
        printState();
    }

    std::string readContentFromFile(const std::string& filePath) {
        std::cout << "READ(" << filePath << ")\n";
        FSNode* node = traverse(filePath);
        std::string result = node ? node->content : "";
        std::cout << "  Content: \"" << result << "\"\n\n";
        return result;
    }

    std::vector<std::string> ls(const std::string& path) {
        std::cout << "LS(" << path << ")\n";
        std::vector<std::string> result;

        if (path == "/") {
            // List root children
            for (auto& p : root->children) {
                result.push_back(p.first);
            }
        } else {
            FSNode* node = traverse(path);
            if (node) {
                if (node->isFile) {
                    // For file, return just the file name (last component)
                    auto parts = parsePath(path);
                    result.push_back(parts.back());
                } else {
                    // For directory, list children (already sorted by map)
                    for (auto& p : node->children) {
                        result.push_back(p.first);
                    }
                }
            }
        }

        std::cout << "  Result: [";
        for (size_t i = 0; i < result.size(); i++) {
            if (i > 0) std::cout << ", ";
            std::cout << "\"" << result[i] << "\"";
        }
        std::cout << "]\n\n";

        return result;
    }

private:
    void printState() {
        std::cout << "  Tree:\n";
        std::cout << "  /\n";
        for (auto& p : root->children) {
            printTree(p.second, "    ", p.first);
        }
        std::cout << "\n";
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

    FileSystem fs;

    std::string line;
    while (std::getline(fin, line)) {
        if (line.empty()) continue;

        std::istringstream iss(line);
        std::string op;
        iss >> op;

        if (op == "mkdir") {
            std::string path;
            iss >> path;
            fs.mkdir(path);
        } else if (op == "addContent") {
            std::string path, content;
            iss >> path;
            std::getline(iss, content);
            // Trim leading space
            if (!content.empty() && content[0] == ' ') {
                content = content.substr(1);
            }
            fs.addContentToFile(path, content);
        } else if (op == "read") {
            std::string path;
            iss >> path;
            fs.readContentFromFile(path);
        } else if (op == "ls") {
            std::string path;
            iss >> path;
            fs.ls(path);
        }
    }

    return 0;
}
