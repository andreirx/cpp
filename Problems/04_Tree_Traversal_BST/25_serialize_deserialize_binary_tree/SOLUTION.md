# Serialize and Deserialize Binary Tree - Solution

## The Core Insight

We need a string representation that captures both **values** and **structure**. The key is encoding null nodes to preserve tree shape.

## Approach 1: Preorder with Null Markers

### Why Preorder?

Preorder (root, left, right) is natural for reconstruction:
1. First value is root
2. Recursively build left subtree
3. Recursively build right subtree

### Why Null Markers?

Without null markers, we can't distinguish structures:
```
    1        1
   /          \
  2            2

Both have preorder [1, 2], but different structures.
With nulls: [1, 2, #, #, #] vs [1, #, 2, #, #]
```

### Serialize Algorithm

```
serialize(node):
  If node is null: return "#"
  Return node.val + "," + serialize(node.left) + "," + serialize(node.right)
```

### Deserialize Algorithm

```
deserialize(data):
  tokens = data.split(",")
  index = 0
  Return buildTree()

buildTree():
  If tokens[index] == "#":
    index++
    Return null

  node = new Node(tokens[index])
  index++
  node.left = buildTree()
  node.right = buildTree()
  Return node
```

### Walkthrough Example

```
Tree:
      1
     / \
    2   3
       / \
      4   5

Serialize:
  serialize(1) = "1," + serialize(2) + "," + serialize(3)
  serialize(2) = "2," + "#," + "#"
  serialize(3) = "3," + serialize(4) + "," + serialize(5)
  serialize(4) = "4," + "#," + "#"
  serialize(5) = "5," + "#," + "#"

Result: "1,2,#,#,3,4,#,#,5,#,#"

Deserialize:
  tokens: [1, 2, #, #, 3, 4, #, #, 5, #, #]

  buildTree(): val=1, left=buildTree(), right=buildTree()
    left: val=2, left=buildTree()=#, right=buildTree()=#
    right: val=3, left=buildTree(), right=buildTree()
      left: val=4, left=#, right=#
      right: val=5, left=#, right=#

Reconstructed tree matches original.
```

## Approach 2: Level Order (BFS)

### Why Level Order?

More intuitive for some. Each level is explicit in the string.

### Serialize

```
queue = [root]
result = []
While queue not empty:
  node = queue.pop()
  If node is null:
    result.append("#")
  Else:
    result.append(node.val)
    queue.push(node.left)
    queue.push(node.right)
Return result.join(",")
```

### Deserialize

```
tokens = data.split(",")
If tokens[0] == "#": return null

root = new Node(tokens[0])
queue = [root]
index = 1

While queue not empty:
  node = queue.pop()

  If tokens[index] != "#":
    node.left = new Node(tokens[index])
    queue.push(node.left)
  index++

  If tokens[index] != "#":
    node.right = new Node(tokens[index])
    queue.push(node.right)
  index++

Return root
```

## Complexity Analysis

**Both approaches:**
- Time: O(n) for serialize, O(n) for deserialize
- Space: O(n) for the string/output

## Edge Cases

1. **Null root**: Serialize as "#", deserialize to null
2. **Single node**: "1,#,#"
3. **Skewed tree**: Many # markers
4. **Negative values**: Handle in parsing

## C++ Implementation (Preorder)

```cpp
class Codec {
public:
    string serialize(TreeNode* root) {
        if (!root) return "#";
        return to_string(root->val) + "," +
               serialize(root->left) + "," +
               serialize(root->right);
    }

    TreeNode* deserialize(string data) {
        istringstream iss(data);
        return buildTree(iss);
    }

private:
    TreeNode* buildTree(istringstream& iss) {
        string token;
        getline(iss, token, ',');

        if (token == "#") return nullptr;

        TreeNode* node = new TreeNode(stoi(token));
        node->left = buildTree(iss);
        node->right = buildTree(iss);
        return node;
    }
};
```

## Format Choices

| Format | Example | Pros | Cons |
|--------|---------|------|------|
| Comma-separated | "1,2,#,#,3" | Simple parsing | Longer strings |
| Space-separated | "1 2 # # 3" | Easy to read | Same |
| Parenthesized | "1(2()()), 3)" | Hierarchical | Complex parsing |
| JSON | {"v":1,"l":{...}} | Standard | Very verbose |

Comma or space separation is typical for interviews.

## Why Index as Reference/Pointer?

In deserialization, we advance through tokens globally:

```cpp
// Must be reference or member variable
TreeNode* buildTree(vector<string>& tokens, int& index)
```

If `index` were passed by value, recursive calls wouldn't advance it correctly.
