#pragma once
// Adapted from the Session 15 practical: data was an int, now each node holds
// an item name (the key the tree is ordered by) and a pointer to the Item.

#include <string>                   // std::string for the key

class Item;                         // Forward declaration: only a pointer is stored

class Node {                        // One node of the binary search tree
public:
    std::string key;                // Lower-case item name; decides where the node goes in the tree
    Item* data;                     // Pointer to the item (owned by Inventory, not by the tree)
    Node* leftChild;                // Subtree of names that come earlier alphabetically
    Node* rightChild;               // Subtree of names that come later alphabetically

    Node(const std::string& key, Item* data);   // Constructor: new nodes are leaves (no children)
    void Display() const;           // Prints the item held by this node
};
