#include "Node.h"                   // Declaration of the Node class
#include "Item.h"                   // Full Item class, needed to print the item
#include <iostream>                 // std::cout

Node::Node(const std::string& key, Item* data) {   // Constructor
    this->key = key;                // Store the search key (item name)
    this->data = data;              // Store the item pointer
    leftChild = nullptr;            // A new node has no left child
    rightChild = nullptr;           // A new node has no right child
}

void Node::Display() const {        // Print this node's item
    std::cout << "  " << *data << "\n";   // Dereference the pointer and use Item's overloaded operator<<
}
