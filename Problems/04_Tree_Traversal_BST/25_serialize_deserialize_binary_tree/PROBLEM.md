# Serialize and Deserialize Binary Tree

**Difficulty:** Hard
**Frequency:** High (senior level)
**Category:** Tree, Design

## Problem Statement
Design an algorithm to serialize and deserialize a binary tree.

## Key Insight
Use preorder traversal with null markers.

```cpp
// Serialize: preorder with "null" for nullptr
string serialize(TreeNode* root) {
    if (!root) return "null,";
    return to_string(root->val) + ","
         + serialize(root->left)
         + serialize(root->right);
}

// Deserialize: rebuild from preorder
TreeNode* deserialize(string data) {
    queue<string> tokens;
    // split by ','
    stringstream ss(data);
    string token;
    while (getline(ss, token, ',')) tokens.push(token);

    return buildTree(tokens);
}

TreeNode* buildTree(queue<string>& tokens) {
    string val = tokens.front(); tokens.pop();
    if (val == "null") return nullptr;

    TreeNode* node = new TreeNode(stoi(val));
    node->left = buildTree(tokens);
    node->right = buildTree(tokens);
    return node;
}
```

This tests encoding structure into flat format - relevant to canvas state serialization!
