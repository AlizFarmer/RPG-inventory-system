#pragma once
// Adapted from the Session 13 practical: data was an int, now it is an Item*.

class Item;                         // Forward declaration: we only store a pointer, so the full class is not needed here

class Link {                        // One element (node) of the linked list
public:
    Item* data;                     // Pointer to the item stored in this link (the Inventory owns the item)
    Link* next;                     // Pointer to the next link in the list, nullptr if this is the last one

    Link(Item* data);               // Constructor: stores the item and starts with no next link
    void Display() const;           // Prints the item held by this link
};
