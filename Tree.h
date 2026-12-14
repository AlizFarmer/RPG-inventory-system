#pragma once
// Adapted from the Session 15 practical. Orders items by name so the
// Inventory can search by name quickly and list items alphabetically.
// Delete, Count, Height and the destructor were added for this system.

#include <string>                                   // std::string keys
#include "Node.h"                                   // The Node class the tree is made of

class Tree {                                        // Binary search tree: smaller keys left, larger keys right
private:
    Node* root;                                     // Top node of the tree (nullptr when empty); private for encapsulation
    int count;                                      // Number of nodes in the tree

    void DisplayInOrder(Node* localRoot) const;     // Recursive left-root-right print (from the practical)
    Node* Delete(Node* localRoot, const std::string& key, bool& deleted);   // Recursive helper for Delete
    void Destroy(Node* localRoot);                  // Recursive helper that frees every node
    int Height(Node* localRoot) const;              // Recursive helper that measures a subtree

public:
    Tree();                                         // Constructor: creates an empty tree
    ~Tree();                                        // Destructor: frees every node
    Tree(const Tree&) = delete;                     // Copying disabled: two trees would share nodes
    Tree& operator=(const Tree&) = delete;          // Assignment disabled for the same reason

    Node* Find(const std::string& key) const;       // Finds a node by key - O(log n) average, O(n) worst
    bool Insert(const std::string& key, Item* data);   // Adds a node; false if the key already exists
    bool Delete(const std::string& key);            // Removes a node; false if the key was not found
    void DisplayInOrder() const;                    // Prints all items in alphabetical order - O(n)
    bool IsEmpty() const;                           // True if the tree has no nodes
    int Count() const;                              // Number of nodes - O(1)
    int Height() const;                             // Number of levels - O(n)
    void Clear();                                   // Removes every node
};
