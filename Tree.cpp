#include "Tree.h"                                   // Declaration of the Tree class

Tree::Tree() {                                      // Constructor
    root = nullptr;                                 // The tree starts with no nodes
    count = 0;                                      // Node count starts at zero
}

Tree::~Tree() {                                     // Destructor
    Clear();                                        // Free every node so there are no memory leaks
}

// Practical version crashed on an empty tree (it read root->data before checking for nullptr).
Node* Tree::Find(const std::string& key) const {    // Search for a key
    Node* current = root;                           // Start at the top of the tree
    while (current != nullptr && current->key != key) {   // Keep going while there are nodes and this one is not a match
        if (key < current->key) {                   // The key comes earlier alphabetically...
            current = current->leftChild;           // ...so it can only be in the left subtree
        } else {                                    // The key comes later alphabetically...
            current = current->rightChild;          // ...so it can only be in the right subtree
        }
    }
    return current;                                 // The matching node, or nullptr if we fell off the tree
}

bool Tree::Insert(const std::string& key, Item* data) {   // Add a new key/item pair
    Node* newNode = new Node(key, data);            // Create the new node on the heap
    if (root == nullptr) {                          // The tree is empty...
        root = newNode;                             // ...so the new node becomes the root
        ++count;                                    // One node in the tree
        return true;                                // Inserted successfully
    }
    Node* current = root;                           // Start the search for a free spot at the root
    Node* parent = nullptr;                         // Will hold the node the new node attaches to
    while (true) {                                  // Loop until a free spot is found
        parent = current;                           // Remember the node we are about to leave
        if (key == current->key) {                  // Key already exists (not in the practical version)
            delete newNode;                         // Free the unused node to avoid a leak
            return false;                           // Report that nothing was inserted
        }
        if (key < current->key) {                   // New key comes earlier: go left
            current = current->leftChild;           // Step to the left child
            if (current == nullptr) {               // No left child: this is the free spot
                parent->leftChild = newNode;        // Attach the new node as the left child
                ++count;                            // One more node in the tree
                return true;                        // Inserted successfully
            }
        } else {                                    // New key comes later: go right
            current = current->rightChild;          // Step to the right child
            if (current == nullptr) {               // No right child: this is the free spot
                parent->rightChild = newNode;       // Attach the new node as the right child
                ++count;                            // One more node in the tree
                return true;                        // Inserted successfully
            }
        }
    }
}

bool Tree::Delete(const std::string& key) {         // Public delete: not part of the practical, added for this system
    bool deleted = false;                           // Set to true by the helper if the key is found
    root = Delete(root, key, deleted);              // Start the recursive delete at the root; the root may change
    if (deleted) {                                  // A node was removed...
        --count;                                    // ...so lower the count
    }
    return deleted;                                 // Tell the caller whether anything was removed
}

Node* Tree::Delete(Node* localRoot, const std::string& key, bool& deleted) {   // Recursive delete helper
    if (localRoot == nullptr) {                     // Empty subtree: the key is not here
        return nullptr;                             // Nothing changes
    }
    if (key < localRoot->key) {                     // Key comes earlier...
        localRoot->leftChild = Delete(localRoot->leftChild, key, deleted);    // ...so delete from the left subtree
    } else if (key > localRoot->key) {              // Key comes later...
        localRoot->rightChild = Delete(localRoot->rightChild, key, deleted);  // ...so delete from the right subtree
    } else {                                        // This is the node to delete
        deleted = true;                             // Record that the key was found
        if (localRoot->leftChild == nullptr) {      // Case 1 and 2: no left child
            Node* replacement = localRoot->rightChild;   // The right child (possibly nullptr) takes its place
            delete localRoot;                       // Free the deleted node
            return replacement;                     // Parent now points at the replacement
        }
        if (localRoot->rightChild == nullptr) {     // Case 2: only a left child
            Node* replacement = localRoot->leftChild;    // The left child takes its place
            delete localRoot;                       // Free the deleted node
            return replacement;                     // Parent now points at the replacement
        }
        Node* successor = localRoot->rightChild;    // Case 3: two children - start looking for the in-order successor
        while (successor->leftChild != nullptr) {   // The successor is the left-most node of the right subtree
            successor = successor->leftChild;       // Keep moving left
        }
        localRoot->key = successor->key;            // Copy the successor's key into this node
        localRoot->data = successor->data;          // Copy the successor's item pointer into this node
        bool ignored = false;                       // The count was already handled, so ignore this flag
        localRoot->rightChild = Delete(localRoot->rightChild, successor->key, ignored);   // Remove the successor's original node
    }
    return localRoot;                               // Return this subtree's (possibly updated) root to the parent
}

void Tree::DisplayInOrder() const {                 // Public wrapper so callers do not need access to root
    DisplayInOrder(root);                           // Start the recursive print at the root
}

void Tree::DisplayInOrder(Node* localRoot) const {  // Recursive in-order traversal (from the practical)
    if (localRoot != nullptr) {                     // Stop at empty subtrees
        DisplayInOrder(localRoot->leftChild);       // Print everything that comes earlier alphabetically
        localRoot->Display();                       // Print this node
        DisplayInOrder(localRoot->rightChild);      // Print everything that comes later alphabetically
    }
}

bool Tree::IsEmpty() const {                        // Is the tree empty?
    return root == nullptr;                         // Empty when there is no root
}

int Tree::Count() const {                           // Number of nodes
    return count;                                   // Kept up to date by Insert and Delete
}

int Tree::Height() const {                          // Height of the whole tree
    return Height(root);                            // Measure from the root
}

int Tree::Height(Node* localRoot) const {           // Recursive height helper
    if (localRoot == nullptr) {                     // An empty subtree...
        return 0;                                   // ...has height 0
    }
    int left = Height(localRoot->leftChild);        // Height of the left subtree
    int right = Height(localRoot->rightChild);      // Height of the right subtree
    return 1 + (left > right ? left : right);       // This level plus the taller subtree
}

void Tree::Clear() {                                // Remove every node
    Destroy(root);                                  // Free all nodes
    root = nullptr;                                 // The tree is now empty
    count = 0;                                      // Reset the count
}

void Tree::Destroy(Node* localRoot) {               // Post-order delete: children before parent
    if (localRoot != nullptr) {                     // Stop at empty subtrees
        Destroy(localRoot->leftChild);              // Free the left subtree
        Destroy(localRoot->rightChild);             // Free the right subtree
        delete localRoot;                           // Free this node (its Item is owned by Inventory)
    }
}
