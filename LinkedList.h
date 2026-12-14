#pragma once
// Adapted from the Session 13 practical. Stores Item* instead of int and
// searches by item ID. Used by Inventory to hold every item the player carries.

#include "Link.h"                                   // The Link (node) class this list is made of

class LinkedList {                                  // Singly linked list of Link objects
private:
    Link* first;                                    // Pointer to the first link (nullptr when the list is empty); private for encapsulation
    int count;                                      // Number of links in the list, so Count() is O(1)

public:
    LinkedList();                                   // Constructor: creates an empty list
    ~LinkedList();                                  // Destructor: frees any links still in the list
    LinkedList(const LinkedList&) = delete;         // Copying disabled: two lists would share the same links
    LinkedList& operator=(const LinkedList&) = delete;  // Assignment disabled for the same reason

    bool IsEmpty() const;                           // True if the list has no links
    void Insert(Link* newLink);                     // Adds a link at the front - O(1)
    void Display() const;                           // Prints every item from first to last - O(n)
    Link* Find(int key) const;                      // Finds the link whose item has this ID - O(n)
    Link* Delete(int key);                          // Unlinks and returns the link whose item has this ID - O(n)
    Link* Delete();                                 // Unlinks and returns the first link - O(1)
    Link* GetFirst() const;                         // Gives read access to the first link so callers can walk the list
    int Count() const;                              // Number of links - O(1)
};
