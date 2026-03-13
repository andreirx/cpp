# Hash Map to Vector Move Semantics Visualized

You asked a very insightful question: **"If a hash map uses linked lists under the hood, how do we use move semantics to dump its contents into a vector?"**

This visualization is based on the **"Group Anagrams"** problem, where we build an `std::unordered_map<std::string, std::vector<std::string>>`. 

Here is the exact code snippet we are analyzing:
```cpp
for (auto& pair : anagramGroups) {
    // pair.second is a std::vector<std::string> inside the map's node!
    result.push_back(std::move(pair.second));
}
```

## 1. What a Hash Map Really Looks Like

You are absolutely right that a typical `std::unordered_map` uses an array of buckets, where each bucket points to a linked list of nodes (to handle collisions).

However, what is inside each node? A hash map node holds a `std::pair<const Key, Value>`. In our case, `Value` is a `std::vector<std::string>`.

Here is a diagram of the memory layout **before** the move:

```text
=================== [ STACK / HASH TABLE INTERNAL MEMORY ] ===================

[ std::unordered_map ]
 Bucket Array
  [ 0 ] ---> [ Node A ] ---> NULL
  [ 1 ] ---> NULL
  [ 2 ] ---> [ Node B ] ---> [ Node C ] ---> NULL

Let's look closely at [ Node A ] inside the Linked List:

+-------------------------------------------------------------+
| Node A (Memory allocated on heap for the linked list node)  |
|-------------------------------------------------------------|
| next_node_ptr: NULL                                         |
| hash_value: 39485739                                        |
|                                                             |
| pair:                                                       |
|   .first (Key): "aet"                                       |
|   .second (Value: std::vector<std::string>):                |
|       +-------------------+                                 |
|       | data_ptr: 0x1234  | -----> (Points to heap buffer)  |
|       | size: 3           |                                 |
|       | capacity: 4       |                                 |
|       +-------------------+                                 |
+-------------------------------------------------------------+

=================== [ HEAP MEMORY (Allocated by Vector) ] ====================
                     
      0x1234: [ "eat", "tea", "ate", (empty slot) ]
```

Notice that the `std::vector` inside the hash map node **does not store its elements directly inside the node**. It only stores a pointer (`data_ptr`), a `size`, and a `capacity` (usually 24 bytes in total). The actual array of strings lives somewhere else on the heap!

---

## 2. What Happens During `std::move`

When we call `std::move(pair.second)` inside `result.push_back(...)`, we are **not** moving the hash map nodes, and we are **not** breaking the hash map's linked lists. 

Instead, we are specifically targeting the `std::vector<std::string>` that lives inside the node.

`std::move` casts `pair.second` to an rvalue reference, triggering the vector's move constructor for the new element being added to `result`. 

The vector's move constructor is extremely fast. It does **not** copy the strings. It simply "steals" the `data_ptr`, `size`, and `capacity` from the hash map node's vector, and gives them to the new vector inside `result`. It then sets the old vector's pointers to `nullptr` and `0`.

Here is the memory layout **after** the move:

```text
=================== [ STACK / HASH TABLE INTERNAL MEMORY ] ===================

[ Node A ] inside the Hash Map STILL EXISTS, but its vector was "robbed":
+-------------------------------------------------------------+
| Node A                                                      |
|-------------------------------------------------------------|
| next_node_ptr: NULL                                         |
| hash_value: 39485739                                        |
|                                                             |
| pair:                                                       |
|   .first: "aet"                                             |
|   .second:                                                  |
|       +-------------------+                                 |
|       | data_ptr: NULL    | ---X   (Stolen!)                |
|       | size: 0           |                                 |
|       | capacity: 0       |                                 |
|       +-------------------+                                 |
+-------------------------------------------------------------+

[ std::vector<std::vector<std::string>> result ]
+-------------------------------------------------------------+
| data_ptr: 0x9000  ----> (Heap array of inner vectors)       |
| size: 1                                                     |
| capacity: 10                                                |
+-------------------------------------------------------------+

=================== [ HEAP MEMORY (Allocated by vectors) ] ===================

      0x9000:  
      [ 
        Inner Vector 0:
        +-------------------+
        | data_ptr: 0x1234  | -----> (Now I point to the buffer!)
        | size: 3           |
        | capacity: 4       |
        +-------------------+
      ]

      0x1234: [ "eat", "tea", "ate", (empty slot) ]
```

## Summary

1. The hash map's structure (buckets, linked lists, nodes) is **completely unaffected** by the move. The list nodes remain perfectly connected.
2. The `std::pair` inside the node is still there. The constant key string `"aet"` is completely untouched.
3. The `std::vector` inside the node still exists, but it has been left in a **valid but unspecified state** (effectively empty).
4. All the heavy data (the strings on the heap) was instantly transferred to `result` just by copying a few pointers. No allocations or deep string copies were required!
